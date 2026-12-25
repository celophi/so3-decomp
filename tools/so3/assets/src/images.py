"""Decode the textures stored inside the game's models, and write them as PNG files.

A texture is either 32-bit color, or an index per pixel into a palette. To
save time on the way to the graphics chip (the GS), the game mostly uploads
the indexed kind as if it were a smaller 32-bit image. The GS lays out its
memory differently for each pixel size, so the pixels only fall into place
when that memory is read back as indices. I do the same thing here: write the
upload into a small copy of GS memory, then read it back out.
"""

from dataclasses import dataclass
from functools import lru_cache
import struct
import zlib

from tools.so3.formats import require

# Pixel formats, as the GS numbers them.
PSMCT32 = 0x00
PSMT8 = 0x13
PSMT4 = 0x14

# The image header: some flags, then at +4 the image's name and ID, the offset of
# its pixels, the size of its palette, and the palette's offset.
IMAGE_HEADER = struct.Struct("<HH5I")
# The pixel header: width, height, data size, the offset of the upload packet, and the pixel format.
PIXEL_HEADER = struct.Struct("<HHIIH")
# Inside the upload packet: the registers that say where it goes and how big it is, then the data.
BUFFER_REGISTER = 0x20
SIZE_REGISTER = 0x40
UPLOAD_DATA = 0x80
PALETTE_DATA = 0x80
MAX_SIDE = 2048
COLORS_PER_PALETTE = 16


# Which block of a page each square holds, for 32-bit pixels. PSMT8 uses the same order.
BLOCKS_32 = ((0, 1, 4, 5, 16, 17, 20, 21), (2, 3, 6, 7, 18, 19, 22, 23),
             (8, 9, 12, 13, 24, 25, 28, 29), (10, 11, 14, 15, 26, 27, 30, 31))
# The same for PSMT4, whose pages are taller than they are wide in blocks.
BLOCKS_4 = tuple(tuple(BLOCKS_32[column][row] for column in range(4)) for row in range(8))


def _column_order(evens, starts):
    rows = []
    for swapped, first in starts:
        row = evens[len(evens) // 2:] + evens[:len(evens) // 2] if swapped else evens
        rows.append([value + first for value in row])
    return rows


def _pixels_32():
    """Where each pixel of an 8x8 block sits, counted in pixels."""
    return [[pair * 4 + side + 2 * (y & 1) + 16 * (y // 2) for pair in range(4) for side in range(2)] for y in range(8)]


def _pixels_8():
    """Where each pixel of a 16x16 PSMT8 block sits. Every other column of four rows swaps its halves."""
    evens = [0, 4, 16, 20, 32, 36, 48, 52]
    half = _column_order(evens, [(0, 0), (0, 8), (1, 1), (1, 9), (1, 64), (1, 72), (0, 65), (0, 73)])
    half = [row + [value + 2 for value in row] for row in half]
    return half + [[value + 128 for value in row] for row in half]


def _pixels_4():
    """Where each pixel of a 32x16 PSMT4 block sits, counted in half bytes."""
    evens = [0, 8, 32, 40, 64, 72, 96, 104]
    half = _column_order(evens, [(0, 0), (0, 16), (1, 1), (1, 17), (1, 128), (1, 144), (0, 129), (0, 145)])
    half = [[value + 2 * step for step in range(4) for value in row] for row in half]
    return half + [[value + 256 for value in row] for row in half]


@dataclass(frozen=True)
class Layout:
    """How one pixel format fills a page of GS memory."""
    blocks: tuple
    pixels: list

    def addresses(self, width: int, height: int, pages_wide: int) -> list[int]:
        """The position of every pixel, row by row, in units of one pixel."""
        block_height, block_width = len(self.pixels), len(self.pixels[0])
        page_height, page_width = len(self.blocks) * block_height, len(self.blocks[0]) * block_width
        block_size = block_height * block_width
        page_size = block_size * 32
        result = []
        for y in range(height):
            page_row = y // page_height * pages_wide
            blocks = self.blocks[y % page_height // block_height]
            pixels = self.pixels[y % block_height]
            for x in range(width):
                result.append((page_row + x // page_width) * page_size
                              + blocks[x % page_width // block_width] * block_size + pixels[x % block_width])
        return result


LAYOUT_32 = Layout(BLOCKS_32, _pixels_32())
LAYOUTS = {PSMT8: Layout(BLOCKS_32, _pixels_8()), PSMT4: Layout(BLOCKS_4, _pixels_4())}


@lru_cache(maxsize=64)
def _index_order(pixel_format: int, width: int, height: int, upload_width: int, upload_height: int, pages_wide: int):
    """For each pixel of an indexed image, where its index is in the uploaded data."""
    uploaded = {address: position for position, address in
                enumerate(LAYOUT_32.addresses(upload_width, upload_height, pages_wide))}
    result = []
    for address in LAYOUTS[pixel_format].addresses(width, height, pages_wide):
        if pixel_format == PSMT8:
            word, rest = divmod(address, 4)
            result.append((uploaded.get(word, 0) * 4 + rest, 0))
        else:
            word, rest = divmod(address, 8)
            result.append((uploaded.get(word, 0) * 4 + rest // 2, 4 * (rest & 1)))
    return result


@dataclass(frozen=True)
class Image:
    """A decoded texture: four bytes a pixel, with alpha scaled so 255 is opaque.

    The name is the four letters the game finds it by, together with the ID.
    """
    name: int
    ident: int
    width: int
    height: int
    pixels: bytes

    def alpha_kind(self) -> str:
        """Whether the alpha is all solid, cut out (nearly all on or off), or a real blend."""
        alpha = self.pixels[3::4]
        if min(alpha) >= 250:
            return "opaque"
        between = sum(16 < value < 240 for value in alpha)
        return "blend" if between * 5 > len(alpha) else "cutout"


class Texture:
    """A stored texture. The 4-bit kind can have up to 16 palettes, and each part that uses it picks one."""

    def __init__(self, name: int, ident: int, width: int, height: int, colors: list, indices: list | None):
        self.name, self.ident, self.width, self.height = name, ident, width, height
        self._colors, self._indices = colors, indices
        self._images = {}

    def image(self, palette: int = 0) -> Image:
        if palette not in self._images:
            colors = self._colors
            if self._indices is not None:
                first = palette * COLORS_PER_PALETTE
                require(first < len(colors), "part uses a missing palette")
                colors = colors[first:]
                colors = [colors[index % len(colors)] for index in self._indices]
            output = bytearray(b"".join(colors))
            # The GS counts 128 as opaque.
            output[3::4] = bytes(min(value * 2, 255) for value in output[3::4])
            self._images[palette] = Image(self.name, self.ident, self.width, self.height, bytes(output))
        return self._images[palette]


def _palette(data: bytes, start: int, size: int) -> list[bytes]:
    """Read a texture's colors, in the order their indices count them."""
    require(start + size <= len(data), "palette exceeds file")
    colors = [data[at:at + 4] for at in range(start, start + size, 4)]
    if len(colors) < 32:
        return colors
    # The GS stores palettes 16 colors wide, with the middle two of every four groups of eight swapped.
    return [colors[(i & ~0x18) | ((i & 8) << 1) | ((i & 16) >> 1)] for i in range(len(colors) // 32 * 32)]


def decode_image(data: bytes, header: int) -> Texture:
    """Decode the image whose header starts at this offset."""
    require(header + IMAGE_HEADER.size <= len(data), "truncated image header")
    _, _, name, ident, pixel_offset, palette_size, palette_offset = IMAGE_HEADER.unpack_from(data, header)
    require(header + pixel_offset + PIXEL_HEADER.size <= len(data), "image pixels exceed file")
    width, height, size, packet_offset, pixel_format = PIXEL_HEADER.unpack_from(data, header + pixel_offset)
    packet = header + packet_offset
    start = packet + UPLOAD_DATA
    require(start + size <= len(data), "image pixels exceed file")
    destination, = struct.unpack_from("<Q", data, packet + BUFFER_REGISTER)
    upload_width, upload_height = struct.unpack_from("<II", data, packet + SIZE_REGISTER)
    pages_wide, upload_format = max(destination >> 48 & 63, 1), destination >> 56 & 63
    pixels = data[start:start + size]

    if pixel_format == PSMCT32:
        require(0 < width <= MAX_SIDE and 0 < height <= MAX_SIDE, "unsupported image size")
        require(width * height * 4 <= size, "truncated image pixels")
        colors, indices = [pixels[at:at + 4] for at in range(0, width * height * 4, 4)], None
    else:
        require(pixel_format in LAYOUTS, f"unsupported pixel format {pixel_format:#x}")
        if upload_format == PSMCT32:
            # The header has the size of the upload, not of the image inside it.
            width, height = upload_width * 2, upload_height * (2 if pixel_format == PSMT8 else 4)
        require(0 < width <= MAX_SIDE and 0 < height <= MAX_SIDE, "unsupported image size")
        require(width * height <= size * (1 if pixel_format == PSMT8 else 2), "truncated image pixels")
        if upload_format == PSMCT32:
            order = _index_order(pixel_format, width, height, upload_width, upload_height, pages_wide)
            mask = 0xFF if pixel_format == PSMT8 else 0xF
            indices = [pixels[at] >> shift & mask for at, shift in order]
        elif pixel_format == PSMT8:
            indices = list(pixels[:width * height])
        else:
            indices = [value for byte in pixels[:(width * height + 1) // 2] for value in (byte & 15, byte >> 4)]
            indices = indices[:width * height]
        colors = _palette(data, header + palette_offset + PALETTE_DATA, palette_size)
        require(bool(colors), "missing palette")
    return Texture(name, ident, width, height, colors, indices)


def png_file(image: Image) -> bytes:
    def chunk(name: bytes, body: bytes) -> bytes:
        return struct.pack(">I", len(body)) + name + body + struct.pack(">I", zlib.crc32(name + body))

    stride = image.width * 4
    rows = b"".join(b"\0" + image.pixels[at:at + stride] for at in range(0, len(image.pixels), stride))
    header = struct.pack(">IIBBBBB", image.width, image.height, 8, 6, 0, 0, 0)
    return b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", header) + chunk(b"IDAT", zlib.compress(rows, 9)) + chunk(b"IEND", b"")
