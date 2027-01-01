#ifndef SO3_OVERLAYS_3253_00_BATTLE_DEBUG_H
#define SO3_OVERLAYS_3253_00_BATTLE_DEBUG_H

#include "types.h"
#include "overlays/3253-00/debug_allocation.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/lib/counted_list.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/transitions.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libc_guess_0013A4C0.h"

extern const char g_battle_app_cpp_name[];
extern const char g_debug_main_cpp_name[];
extern const char g_system_init_cpp_name[];
extern const char g_init_cpp_name[];
extern const char g_field_classes_create_cpp_name[];
extern const char g_custom_func_cpp_name[];
extern const char g_disc_error_cpp_name[];
extern const char g_chr_classes_create_cpp_name[];
extern const char g_damage_draw_cpp_name[];
extern const char g_stencil_clear_object_cpp_name[];
extern const char g_base2_dobject_cpp_name[];
extern const char g_spectacles_cpp_name[];
extern const char g_gameover_cpp_name[];
extern const char g_select_target_cpp_name[];
extern const char g_controllerpool_h_name_4[];
extern const char g_controller_h_name[];
extern const char g_kernel_cpp_name[];
extern const char g_camp_cpp_name[];
extern const char g_battle_camp_cpp_name[];
extern const char g_battle_result_cpp_name[];
extern const char g_battlecollectioncounter_cpp_name[];
extern const char g_ssf_handler_btl_cpp_name[];
extern const char g_bonus_draw_cpp_name[];
extern const char g_camera_element_cpp_name[];
extern const char g_battle_win_calc_cpp_name[];
extern const char g_battle_end_cpp_name[];
extern const char g_dcp_format[];
extern const char g_dcp_err_byte_format[];
extern const char g_read_set_drm_text[];
extern const char g_read_end_callback_wainting_text[];
extern const char g_drm_error_text[];
extern const char g_ghost_trail_cpp_name[];
extern const char g_tech_name_cpp_name[];
extern const char g_afx_h_name_2[];
extern const char g_equip_change_cpp_name[];
extern const char g_magic_manager_cpp_name[];
extern const char g_field_cpp_name[];
extern const char g_btl_fld_eff_falling_rock_cpp_name[];
extern const char g_btl_fld_rock_emitter_cpp_name[];
extern const char g_btl_eff_noise_filter_cpp_name[];
extern const char g_btl_eff_item_ball_cpp_name[];
extern const char g_k_framefilter_cpp_name[];
extern const char g_btl_eff_boss_dying_cpp_name[];
extern const char g_boss_dying_process_cpp_name[];
extern const char g_collision_chr_cpp_name[];
extern const char g_base_polygon_cpp_name[];
extern const char g_player_chr_cpp_name[];
extern const char g_skill_start_effect_cpp_name[];
extern const char g_skill_start_effect_line_text[];
extern const char g_enemy_chr_common_cpp_name[];
extern const char g_general_flight_object_ac_text[];
extern const char g_general_flight_object_bp_text[];
extern const char g_common_atk_root_emitter_text[];
extern const char g_enemy_chr_cpp_name[];
extern const char g_chr_element_change_clut_cpp_name[];
extern const char g_chr_element3_cpp_name[];
extern const char g_chr_element_cpp_name[];
extern const char g_animation_chr_cpp_name[];
extern const char g_animation_manager_cpp_name[];
extern const char g_animation_kernel_cpp_name[];
extern const char g_reflect_strife_cpp_name[];
extern const char g_reflect_strife_sequencer_text[];
extern const char g_vertical_air_raid_cpp_name[];
extern const char g_vertical_air_raid_sequencer_text[];
extern const char g_blade_reactor_cpp_name[];
extern const char g_blade_reactor_sequencer00_text[];
extern const char g_blade_reactor_sequencer01_text[];
extern const char g_blade_reactor_sequencer02_text[];
extern const char g_fate_enchant_weapon_cpp_name[];
extern const char g_divine_weapon_angel_text[];
extern const char g_icicle_edge_ice_hit_text[];
extern const char g_enchant_weapon_sequencer_text[];
extern const char g_enchant_weapon_object_text[];
extern const char g_ethereal_blast_cpp_name[];
extern const char g_ethereal_blast_sequencer_text[];
extern const char g_shotgun_volt_cpp_name[];
extern const char g_shotgun_volt_sequencer_text[];
extern const char g_shotgun_volt_object_text[];
extern const char g_strayer_void_cpp_name[];
extern const char g_strayer_void_sequencer_text[];
extern const char g_strayer_void_effect_text[];
extern const char g_strayer_void_sequencer2_text[];
extern const char g_souffle_dance_object_cpp_name[];
extern const char g_souffle_dance_cpp_name[];
extern const char g_souffle_dance_sequencer_text[];
extern const char g_souffle_dance_object_text[];
extern const char g_frozen_dagger_effect_cpp_name[];
extern const char g_frozen_dagger_ice_smoke_text[];
extern const char g_frozen_dagger_ice_tail_text[];
extern const char g_frozen_dagger_ice_hit_text[];
extern const char g_frozen_dagger_object_text[];
extern const char g_frozen_dagger_object_cpp_name[];
extern const char g_frozen_dagger_start_wave_text[];
extern const char g_frozen_dagger_cpp_name[];
extern const char g_frozen_dagger_sequencer_text[];
extern const char g_frozen_dagger_effect_text[];
extern const char g_doqun_blast_cpp_name[];
extern const char g_doqun_blast_sequencer_text[];
extern const char g_beyond_lure_cpp_name[];
extern const char g_beyond_lure_sequencer_text[];
extern const char g_beyond_lure_effect_text[];
extern const char g_fairy_arts_circle_text[];
extern const char g_fairy_arts_cpp_name[];
extern const char g_fairy_arts_sequencer_text[];
extern const char g_fairy_arts_object_text[];
extern const char g_dream_combo_cpp_name[];
extern const char g_dream_combo_sequencer_text[];
extern const char g_dream_combo_object_text[];
extern const char g_papapa_splash_cpp_name[];
extern const char g_papapa_splash_sequencer_text[];
extern const char g_last_ditch_cpp_name[];
extern const char g_last_ditch_sequencer_text[];
extern const char g_last_ditch_object_text[];
extern const char g_tri_funnel_cpp_name[];
extern const char g_tri_funnel_sequencer_text[];
extern const char g_tri_funnel_fish_text[];
extern const char g_tri_funnel_ball_text[];
extern const char g_tri_funnel_bee_text[];
extern const char g_tri_funnel_object_cpp_name[];
extern const char g_tri_funnel_bee_laser_text[];
extern const char g_tri_funnel_ball_explode_text[];
extern const char g_tri_funnel_fish_ripple_text[];
extern const char g_turrell_mine_cpp_name[];
extern const char g_turrell_mine_mine_text[];
extern const char g_turrell_mine_sequencer_text[];
extern const char g_turrell_mine_set_up_text[];
extern const char g_heat_whip_cpp_name[];
extern const char g_heat_whip_sequencer_text[];
extern const char g_heat_whip_object_text[];
extern const char g_heat_axe_cpp_name[];
extern const char g_heat_axe_sequencer_text[];
extern const char g_heat_axe_object_text[];
extern const char g_canon_shield_object_cpp_name[];
extern const char g_canon_shield_missile_text[];
extern const char g_canon_shield_explode_text[];
extern const char g_canon_shield_root_emitter_text[];
extern const char g_canon_shield_cpp_name[];
extern const char g_canon_shield_sequencer_text[];
extern const char g_ex_arm_sequencer_text[];
extern const char g_stream_attack_object_cpp_name[];
extern const char g_stream_attack_laser_text[];
extern const char g_stream_attack_shell_text[];
extern const char g_stream_attack_cpp_name[];
extern const char g_stream_attack_sequencer_text[];
extern const char g_stream_attack_object_text[];
extern const char g_star_fall_cpp_name[];
extern const char g_star_fall_sequencer00_text[];
extern const char g_sieg_beam_cpp_name[];
extern const char g_sieg_beam_sequencer_text[];
extern const char g_kyoumensatsu_cpp_name[];
extern const char g_kyoumensatsu_sequencer_text[];
extern const char g_kageharai_cpp_name[];
extern const char g_kageharai_sequencer_text[];
extern const char g_fujin_seiraiha_cpp_name[];
extern const char g_fujin_seiraiha_sequencer_text[];
extern const char g_raikouha_cpp_name[];
extern const char g_raikouha_sequencer_text[];
extern const char g_raikouha_effect_text[];
extern const char g_shisentou_cpp_name[];
extern const char g_shisentou_sequencer_text[];
extern const char g_shisentou_object_text[];
extern const char g_nel_cpp_name[];
extern const char g_nel_aerial_text[];
extern const char g_fugasumi_cpp_name[];
extern const char g_fugasumi_sequencer_text[];
extern const char g_fugasumi_object_text[];
extern const char g_fujin_cpp_name[];
extern const char g_fujin_sequencer_text[];
extern const char g_fujin_object_text[];
extern const char g_uraouka_sakkou_cpp_name[];
extern const char g_uraouka_sakkou_sequencer_text[];
extern const char g_uraouka_sakkou_object_text[];
extern const char g_touga_object_cpp_name[];
extern const char g_touga_cpp_name[];
extern const char g_touga_sequencer_text[];
extern const char g_touga_ice_hit_text[];
extern const char g_touga_kunai_text[];
extern const char g_kokuyousen_cpp_name[];
extern const char g_kokuyousen_sequencer_text[];
extern const char g_kokuyousen_effect_text[];
extern const char g_radiation_device_object_cpp_name[];
extern const char g_radiation_device_laser_text[];
extern const char g_radiation_device_cpp_name[];
extern const char g_radiation_device_sequencer_text[];
extern const char g_radiation_device_bit_text[];
extern const char g_trident_arts_cpp_name[];
extern const char g_trident_arts_sequencer_text[];
extern const char g_crescent_locus_cpp_name[];
extern const char g_crescent_locus_sequencer_text[];
extern const char g_burst_emission_object_cpp_name[];
extern const char g_burst_emission_hit_effect_text[];
extern const char g_burst_emission_cpp_name[];
extern const char g_burst_emission_sequencer_text[];
extern const char g_burst_emission_object_text[];
extern const char g_magnetic_field_object_cpp_name[];
extern const char g_magnetic_field_light_map_text[];
extern const char g_magnetic_field_around_wave_text[];
extern const char g_magnetic_field_shock_wave_text[];
extern const char g_magnetic_field_cpp_name[];
extern const char g_magnetic_field_object_text[];
extern const char g_maria_cpp_name[];
extern const char g_maria_normal_laser_object_text[];
extern const char g_laser_emission_cpp_name[];
extern const char g_laser_emission_sequencer_text[];
extern const char g_laser_emission_object_text[];
extern const char g_gravity_villet_object_cpp_name[];
extern const char g_gravity_villet_start_wave_text[];
extern const char g_gravity_villet_cpp_name[];
extern const char g_gravity_villet_sequencer_text[];
extern const char g_gravity_villet_object_text[];
extern const char g_aiming_device_cpp_name[];
extern const char g_aiming_device_sequencer_text[];
extern const char g_aiming_device_object_text[];
extern const char g_pluto_horn_cpp_name[];
extern const char g_pluto_horn_sequencer_text[];
extern const char g_pluto_horn_object_text[];
extern const char g_pulse_emission_cpp_name[];
extern const char g_pulse_emission_sequencer_text[];
extern const char g_pulse_emission_particle_text[];
extern const char g_pulse_emission_object_text[];
extern const char g_pulse_emission_faint_light_text[];
extern const char g_aerial_raid_cpp_name[];
extern const char g_aerial_raid_sequencer_text[];
extern const char g_aerial_raid_effect_text[];
extern const char g_acrobat_locus_cpp_name[];
extern const char g_acrobat_locus_sequencer_text[];
extern const char g_acrobat_locus_effect_text[];
extern const char g_current_knuckle_cpp_name[];
extern const char g_current_knuckle_sequencer_text[];
extern const char g_might_discharge_object_cpp_name[];
extern const char g_might_discharge_shock_wave_ball_text[];
extern const char g_might_discharge_faint_light_text[];
extern const char g_might_discharge_light_text[];
extern const char g_might_discharge_cpp_name[];
extern const char g_might_discharge_sequencer_text[];
extern const char g_might_discharge_object_text[];
extern const char g_burst_tackle_cpp_name[];
extern const char g_burst_tackle_hit_line_text[];
extern const char g_burst_tackle_shock_wave_text[];
extern const char g_burst_tackle_sequencer_text[];
extern const char g_burst_tackle_effect_text[];
extern const char g_might_hammer_cpp_name[];
extern const char g_might_hammer_sequencer_text[];
extern const char g_flash_chariot_cpp_name[];
extern const char g_flash_chariot_sequencer_text[];
extern const char g_flash_chariot_effect_text[];
extern const char g_been_bugger_cpp_name[];
extern const char g_been_bugger_sequencer_text[];
extern const char g_been_bugger_effect_text[];
extern const char g_max_extension_cpp_name[];
extern const char g_max_extension_sequencer_text[];
extern const char g_max_extension_shell_text[];
extern const char g_infinity_arts_cpp_name[];
extern const char g_infinity_arts_sequencer_text[];
extern const char g_goumashou_cpp_name[];
extern const char g_goumashou_sequencer_text[];
extern const char g_kouryuha_cpp_name[];
extern const char g_kouryuha_sequencer_text[];
extern const char g_shoreppa_cpp_name[];
extern const char g_shoreppa_sequencer_text[];
extern const char g_kikousyou_object_cpp_name[];
extern const char g_kikousyou_cpp_name[];
extern const char g_kikousyou_sequencer_text[];
extern const char g_kikousyou_object_text[];
extern const char g_masyouheki_cpp_name[];
extern const char g_masyouheki_sequencer_text[];
extern const char g_makousen_object_cpp_name[];
extern const char g_makousen_object_particle_text[];
extern const char g_makousen_cpp_name[];
extern const char g_makousen_sequencer_text[];
extern const char g_makousen_object_text[];
extern const char g_ku_ha_zan_cpp_name[];
extern const char g_kuhazan_sequencer_text[];
extern const char g_kuhazan_object_text[];
extern const char g_mugen_kuhazan_cpp_name[];
extern const char g_mugen_kuhazan_sequencer_text[];
extern const char g_mugen_kuhazan_object_text[];
extern const char g_mugen_souhazan_cpp_name[];
extern const char g_mugen_souhazan_sequencer_text[];
extern const char g_souhazan_cpp_name[];
extern const char g_souhazan_sequencer_text[];
extern const char g_blood_scylla_skill_cpp_name[];
extern const char g_blood_scylla_skill_sequencer_text[];
extern const char g_explosion_skill_cpp_name[];
extern const char g_explosion_skill_sequencer_text[];
extern const char g_ifrit_sword_skill_cpp_name[];
extern const char g_ifrit_sword_skill_sequencer_text[];
extern const char g_sophia_cpp_name[];
extern const char g_lightning_blast_skill_cpp_name[];
extern const char g_lightning_blast_skill_sequencer_text[];
extern const char g_base_polygon_object_h_name[];
extern const char g_frey_cpp_name[];
extern const char g_lucifer_after_cpp_name[];
extern const char g_explosion_flush_text[];
extern const char g_bio_chimera_cpp_name[];
extern const char g_bio_chimera_poison_map_text[];
extern const char g_bio_chimera_poison_particle_text[];
extern const char g_executioner03_cpp_name[];
extern const char g_gabriel_celesta_cpp_name[];
extern const char g_iseria_queen_cpp_name[];
extern const char g_larva_crab_cpp_name[];
extern const char g_general_flight_object_ac_text_2[];
extern const char g_shadow_savant_cpp_name[];
extern const char g_robinwind_cpp_name[];
extern const char g_ram_guardian_cpp_name[];
extern const char g_shrieker_cpp_name[];
extern const char g_shrieker_sound_wave_text[];
extern const char g_pyro_hydra_cpp_name[];
extern const char g_soldier04_cpp_name[];
extern const char g_belial_cpp_name[];
extern const char g_ckatrice_cpp_name[];
extern const char g_make_rockfall_object_bp_text[];
extern const char g_machine06_cpp_name[];
extern const char g_lesser_demon_cpp_name[];
extern const char g_current_fish_cpp_name[];
extern const char g_current_fish_sound_wave_text[];
extern const char g_novas_blaze_cpp_name[];
extern const char g_grape_vine_cpp_name[];
extern const char g_giant_bat_cpp_name[];
extern const char g_romper_bat_shocking_pulse_text[];
extern const char g_chimera_cpp_name[];
extern const char g_dragon_zombie_cpp_name[];
extern const char g_love_witch_cpp_name[];
extern const char g_love_witch_special_attack_text[];
extern const char g_love_witch_low_attack_text[];
extern const char g_huge_spider_cpp_name[];
extern const char g_huge_spider_sticky_wave_text[];
extern const char g_huge_spider_spider_net_text[];
extern const char g_machine07_cpp_name[];
extern const char g_fire_corpse_cpp_name[];
extern const char g_fire_corpse_missile_text[];
extern const char g_slime_cpp_name[];
extern const char g_slime_cell_text[];
extern const char g_bat_cpp_name[];
extern const char g_sg_cpp_name[];
extern const char g_sg_bullet_text[];
extern const char g_sg_special_attack1_text[];
extern const char g_scorpion_cpp_name[];
extern const char g_scorpion_thunder_stroke_text[];
extern const char g_big_foot_cpp_name[];
extern const char g_aqua_regia_cpp_name[];
extern const char g_brass_dragon_cpp_name[];
extern const char g_brass_dragon_greater_howling_sphere_text[];
extern const char g_earth_dragon_cpp_name[];
extern const char g_earth_dragon_arial_howling_sphere_text[];
extern const char g_earth_pluto_cpp_name[];
extern const char g_earth_grave_pluto_field_modify_data_text[];
extern const char g_blair_cpp_name[];
extern const char g_dragoon_cpp_name[];
extern const char g_greater_demon_cpp_name[];
extern const char g_succubus_cpp_name[];
extern const char g_enemy_albel_cpp_name[];
extern const char g_kuhazan_sequencer_text_2[];
extern const char g_kuhazan_object_text_2[];
extern const char D_3E8170[];
extern const char g_item_eff_object_cpp_name[];
extern const char g_item_eff_base_cpp_name[];
extern const char g_item_effects_cpp_name[];
extern const char g_guard_mark_eff_custom_cpp_name[];
extern const char g_guard_mark_eff_custom_multi_wave_text[];
extern const char g_thunder_strike_cpp_name[];
extern const char g_thunder_strike_object_text[];
extern const char g_thunder_strike_sequencer_text[];
extern const char g_thunder_flare_object_cpp_name[];
extern const char g_thunder_flare_shock_wave_text[];
extern const char g_thunder_flare_girth_particle_text[];
extern const char g_thunder_flare_outside_thunder_text[];
extern const char g_thunder_flare_explode_thunder_text[];
extern const char g_thunder_flare_faint_light_text[];
extern const char g_thunder_flare_light_text[];
extern const char g_thunder_flare_cpp_name[];
extern const char g_thunder_flare_object_text[];
extern const char g_thunder_flare_sequencer_text[];
extern const char g_magic_kernel_cpp_name[];
extern const char g_southern_cross_cpp_name[];
extern const char g_southern_cross_object_text[];
extern const char g_southern_cross_sequencer_text[];
extern const char g_silence_cpp_name[];
extern const char g_silence_object_text[];
extern const char g_silence_sequencer_text[];
extern const char g_rock_rain_cpp_name[];
extern const char g_rock_rain_object_text[];
extern const char g_rock_rain_sequencer_text[];
extern const char g_reflection_cpp_name[];
extern const char g_reflection_object_text[];
extern const char g_reflection_sequencer_text[];
extern const char g_raze_dead_cpp_name[];
extern const char g_raze_dead_object_text[];
extern const char g_raze_dead_sequencer_text[];
extern const char g_ray_object_cpp_name[];
extern const char g_ray_bullet_spark_effect_text[];
extern const char g_ray_bullet_shock_wave_text[];
extern const char g_ray_explode_sphere_text[];
extern const char g_ray_object_sphere_task_is_text[];
extern const char g_ray_laser_text[];
extern const char g_ray_shock_wave_text[];
extern const char g_ray_cpp_name[];
extern const char g_ray_bullet_text[];
extern const char g_ray_sky_circle_text[];
extern const char g_ray_ground_circle_text[];
extern const char g_protection_cpp_name[];
extern const char g_protection_object_text[];
extern const char g_protection_sequencer_text[];
extern const char g_press_object_cpp_name[];
extern const char g_press_smoke_text[];
extern const char g_press_field_modify_data_text[];
extern const char g_press_cpp_name[];
extern const char g_press_object_text[];
extern const char g_press_sequencer_text[];
extern const char g_press_barnny_text[];
extern const char g_meteo_swarm_cpp_name[];
extern const char g_meteo_swarm_sequencer_text[];
extern const char g_mereo_swarm_meteo_text[];
extern const char g_meteo_swarm_object_cpp_name[];
extern const char g_meteo_swarm_explode_text[];
extern const char g_magic_start_effect_cpp_name[];
extern const char g_lightning_bind_cpp_name[];
extern const char g_lightning_blast_object_text[];
extern const char g_lightning_blast_sequencer_text[];
extern const char g_lightning_blast_object_cpp_name[];
extern const char g_lightning_blast_thunder_text[];
extern const char g_ifrit_sword_cpp_name[];
extern const char g_ifrit_sword_object_text[];
extern const char g_ifrit_sword_sequencer_text[];
extern const char g_ice_needle_object_cpp_name[];
extern const char g_ice_needle_cpp_name[];
extern const char g_ice_needle_ice_tail_text[];
extern const char g_ice_needle_ice_hit_text[];
extern const char g_ice_needle_object_text[];
extern const char g_ice_needle_sequencer_hit_text[];
extern const char g_healing_cpp_name[];
extern const char g_healing_effect_text[];
extern const char g_healing_sequencer_text[];
extern const char g_growth_cpp_name[];
extern const char g_growth_object_text[];
extern const char g_growth_sequencer_text[];
extern const char g_gravitation_object_cpp_name[];
extern const char g_gravitation_field_modify_data_text[];
extern const char g_gravitation_cpp_name[];
extern const char g_gravitation_object_text[];
extern const char g_gravitation_sequencer_text[];
extern const char g_gremlin_lair_cpp_name[];
extern const char g_gremlin_lair_gate_text[];
extern const char g_gremlin_lair_sequencer_text[];
extern const char g_gremlin_lair_object_cpp_name[];
extern const char g_gremlin_lair_hamster_text[];
extern const char g_gremlin_lair_rabbit_text[];
extern const char g_fire_bolt_object_cpp_name[];
extern const char g_fire_bolt_explode_text[];
extern const char g_fire_bolt_faint_light_text[];
extern const char g_fire_bolt_light_text[];
extern const char g_fire_bolt_cpp_name[];
extern const char g_fire_bolt_object_text[];
extern const char g_fire_bolt_sequencer_text[];
extern const char g_fire_bolt_start_wave_text[];
extern const char g_fairy_object_cpp_name[];
extern const char g_fairy_light_particle_text[];
extern const char g_fairy_light_faint_light_text[];
extern const char g_fairy_light_light_text[];
extern const char g_fairy_light_cpp_name[];
extern const char g_fairy_light_sequencer_text[];
extern const char g_fairy_light_object_text[];
extern const char g_explosion_object_cpp_name[];
extern const char g_explosion_contrace_wave_text[];
extern const char g_explosion_expansion_wave_text[];
extern const char g_explosion_flush_text_2[];
extern const char g_explosion_cpp_name[];
extern const char g_explosion_object_text[];
extern const char g_explosion_sequencer_text[];
extern const char g_earth_grave_cpp_name[];
extern const char g_ethereal_blast_effect_text_2[];
extern const char g_earth_grave_sequencer_text[];
extern const char g_deep_freeze_cpp_name[];
extern const char g_deep_freeze_object_text[];
extern const char g_deep_freeze_sequencer_text[];
extern const char g_dark_circle_cpp_name[];
extern const char g_dark_circle_object_text[];
extern const char g_dark_circle_sequencer_text[];
extern const char g_dark_circle_object_cpp_name[];
extern const char g_dark_circle_soul_text[];
extern const char g_cure_condition_cpp_name[];
extern const char g_cure_condition_object_text[];
extern const char g_cure_condition_sequencer_text[];
extern const char g_blood_scylla_object_cpp_name[];
extern const char g_blood_scylla_cure_effect_text[];
extern const char g_blood_scylla_object_particle_text[];
extern const char g_blood_scylla_cpp_name[];
extern const char g_blood_scylla_object_text[];
extern const char g_blood_scylla_sequencer_text[];
extern const char g_anti_dote_cpp_name[];
extern const char g_anti_dote_object_text[];
extern const char g_anti_dote_sequencer_text[];
extern const char g_angel_feather_object_cpp_name[];
extern const char g_angel_feather_wave_text[];
extern const char g_angel_feather_cpp_name[];
extern const char g_angel_feather_object_text[];
extern const char g_angel_feather_sequencer_text[];
extern const char g_acid_rain_object_cpp_name[];
extern const char g_acid_rain_hit_smoke_text[];
extern const char g_acid_rain_cpp_name[];
extern const char g_acid_rain_object_text[];
extern const char g_acid_rain_sequencer_text[];
extern const char g_wave_object_h_name[];
extern const char g_thunderobject_cpp_name[];
extern const char g_sphere_object_cpp_name[];
extern const char g_spark_object_cpp_name[];
extern const char g_root_particle_object_cpp_name[];
extern const char g_range_display_object_cpp_name[];
extern const char g_multi_wave_does_not_have_text[];
extern const char g_range_display_effect_cpp_name[];
extern const char g_range_display_effect_circle_text[];
extern const char g_range_display_effect_ring_text[];
extern const char g_multi_wave_object_cpp_name[];
extern const char g_multi_wave_shock_wave_ground_text[];
extern const char g_magic_charge_effect_cpp_name[];
extern const char g_magic_charge_effect_spark_text[];
extern const char g_magic_charge_effect_sphere_text[];
extern const char g_faint_light_object_cpp_name[];
extern const char g_magic_charge_effect_faint_light_text[];
extern const char g_magic_charge_effect_ring_text[];
extern const char g_effect_global_cpp_name[];
extern const char g_magic_charge_sequencer_text[];
extern const char g_light_map_object_cpp_name[];
extern const char g_laser_object_cpp_name[];
extern const char g_hit_mark_effect_cpp_name[];
extern const char g_guts_guard_object_cpp_name[];
extern const char g_guts_guard_break_particle_text[];
extern const char g_guts_guard_texture_user_id_text[];
extern const char g_guts_guard_effect_cpp_name[];
extern const char g_counter_aura_root_emitter_text[];
extern const char g_counter_aura_object_text[];
extern const char g_counter_aura_start_shock_wave_text[];
extern const char g_guts_guard_effect_connection_data_text[];
extern const char g_counter_aura_star_guard_text[];
extern const char g_counter_aura_around_effect_text[];
extern const char g_counter_aura_around_particle_text[];
extern const char g_counter_aura_make_class_text[];
extern const char g_guts_guard_effect_wave_data_text[];
extern const char g_guts_guard_effect_object_text[];
extern const char g_guard_mark_effect_cpp_name[];
extern const char g_general_ripple_laser_multi_wave_text[];
extern const char g_cguard_mark_effect_spark_text[];
extern const char g_elastic_line_object_cpp_name[];
extern const char g_elastic_line_effect_object_text[];
extern const char g_common_object_cpp_name[];
extern const char g_change_clut_object_cpp_name[];
extern const char g_battle_field_modifier_cpp_name[];
extern const char g_cbattle_field_modifier_data_m_p_ratio_bu_text[];
extern const char g_cbattle_field_modifier_data_m_p_ratio_bu_text_2[];
extern const char g_cbattle_field_modifier_data_m_p_land_rat_text[];
extern const char g_field_modifier_land_change_buf_text[];
extern const char D_3EA3F0[];
extern const char D_3EA420[];
extern const char D_3EA440[];
extern const char D_3EA460[];
extern const char g_base_polygon_object_cpp_name[];
extern const char g_base_polygon_filter_text[];
extern const char g_animation_chr_sequencer_text[];
extern const char g_base_polygon_sequencer_text[];
extern const char g_base_polygon_hit_particle_text[];
extern const char g_breath_object_cpp_name[];
extern const char g_breath_sequencer_text[];
extern const char g_breath_light_text[];
extern const char g_breath_element_is_not_text[];
extern const char g_counter_aura_object_cpp_name[];
extern const char g_counter_aura_shock_wave_text[];
extern const char g_btl_status_effect_cpp_name[];
extern const char g_freeze_effect_break_particle_text[];
extern const char g_freeze_effect_chill_text[];
extern const char g_stun_effect_star_particle_text[];
extern const char g_tail_line_object_cpp_name[];
extern const char g_tail_line_element_is_not_text[];
extern const char g_common_battle_skill_effect_cpp_name[];
extern const char g_btl_item_effect_cpp_name[];
extern const char g_item_ice_bullet_light_text[];
extern const char g_item_thunder_light_text[];
extern const char g_item_light_ball_light_text[];
extern const char g_item_fire_light_text[];
extern const char g_general_laser_object_cpp_name[];
extern const char g_general_attack_object_cpp_name[];
extern const char g_general_flight_object_cpp_name[];
extern const char g_sparkobject_h_name[];
extern const char g_particleobject_h_name[];
extern const char g_elasticlineobject_h_name[];
extern const char g_guts_guard_object_h_name[];
extern const char g_guts_guard_object_h_name_2[];
extern const char g_guts_guard_object_h_name_3[];
extern const char g_guts_guard_object_h_name_4[];
extern const char g_wave_object_h_name_2[];
extern const char g_taillineobject_h_name[];
extern const char g_base_effect_h_name[];
extern const char g_base_effect_h_name_2[];
extern const char g_battletutorial_cpp_name[];
extern const char g_battlecollectionimage_cpp_name[];

/**
 * @brief Allocate and construct a widget, recording where the allocation was made.
 * @param line Source line of the allocation.
 * @param file Source file name.
 * @return The widget, or null when out of memory.
 */
template<class T> inline T* allocate_widget(s32 line, const char* file)
{
    return new (line, file) T;
}

/**
 * @brief Create a widget, recording where the allocation was made.
 * @param line Source line of the allocation.
 * @param file Source file name.
 * @return The widget, or null when out of memory.
 */
template<class T> inline T* construct_widget(s32 line, const char* file)
{
    return allocate_widget<T>(line, file);
}

/**
 * @brief Create a widget, recording where the allocation was made.
 * @param line Source line of the allocation.
 * @param file Source file name.
 * @return The widget, or null when out of memory.
 */
// TODO: the callers only match with the new three calls deep; I haven't worked out what the original did.
template<class T> inline T* create_widget(s32 line, const char* file)
{
    return construct_widget<T>(line, file);
}

/** Text shown on the screen for a while by the debug text layer, with vtable D_15A4A8 in main data. */
class BattleDebugText : public LibListSentinel
{
public:
    /** @brief Start with no text, in grey. */
    BattleDebugText()
    {
        memset(text, 0, sizeof(text));
        color = 0x80808080;
        time = 0.0f;
        is_finished = 0;
    }

    virtual ~BattleDebugText()
    {
    }

    /**
     * @brief Draw the text and count its time. It fades out after a while and is then finished.
     * @param line Line above the lower edge of the screen, zero for the lowest one.
     */
    void draw(s32 line);

    char text[0x40];
    u32 color;
    float time;
    u8 is_finished;
};

/** Screen layer that draws the debug texts. */
class BattleDebugTextLayer : public LibListObject
{
public:
    /** @brief Start without texts. */
    BattleDebugTextLayer()
    {
        first = 0;
    }

    virtual ~BattleDebugTextLayer();

    /** @brief Draw the texts, the newest one lowest, and delete the finished ones. */
    virtual void update();

    LibListSentinel* first;
};

/**
 * @brief Put a text at the head of the debug text layer's list.
 * @param layer Layer that shows the text.
 * @param text Text to add.
 */
static inline void battle_add_debug_text(BattleDebugTextLayer* layer, BattleDebugText* text)
{
    if (layer->first != 0)
    {
        layer->first->previous = text;
        text->next = layer->first;
    }

    layer->first = text;
}

/**
 * @brief Show an orange message on the debug text layer.
 * @param message Text object to use.
 * @param text Message.
 */
static inline void battle_show_debug_text(BattleDebugText* message, const char* text)
{
    message->color = 0x802A5AFF;
    memcpy(message->text, text, strlen(text));
    battle_add_debug_text(g_battle->app->effect_textures->debug_texts, message);
}

/**
 * @brief Move the debug text printer to a position in the battle's 640 by 428 screen area.
 * @param x Horizontal position.
 * @param y Vertical position in the doubled height.
 */
static inline void battle_place_debug_print(float x, float y)
{
    g_screen_text->set_position(x * static_cast<float>(g_battle->area_scale_x), y * static_cast<float>(g_battle->area_scale_y) / 2.0f);
}

/**
 * @brief Count a taunt of the player, and award the trophies for taunting ten times against certain bosses.
 * @param self Trophies of the battle.
 * @param actor Actor that taunted.
 */
void count_taunt(BattleTrophies* self, BattleActor* actor);

#endif
