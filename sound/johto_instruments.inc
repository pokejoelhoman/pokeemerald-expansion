	.align 2
voicegroup216:: @
	voice_directsound 60, 0, JohtoWave_dp_timpany_e_16, 255, 248, 0, 205
	voice_directsound 60, 0, JohtoWave_dp_timpany_as_16, 255, 248, 0, 205

	.align 2
voicegroup219:: @
	voice_directsound 60, 0, JohtoWave_dp_tp_cs3_16, 255, 243, 101, 208
	voice_directsound 60, 0, JohtoWave_dp_tp_cs4_16, 255, 243, 101, 208
	voice_directsound 60, 0, JohtoWave_dp_tp_b4_16, 255, 235, 101, 208

	.align 2
voicegroup220:: @
	voice_directsound 60, 0, JohtoWave_dp_trombone_c2_16, 255, 243, 159, 208
	voice_directsound 60, 0, JohtoWave_dp_trombone_c3_16, 255, 243, 159, 208
	voice_directsound 60, 0, JohtoWave_dp_trombone_c4_16, 255, 243, 159, 208

	.align 2
voicegroup229:: @ HGSS main
	voice_keysplit voicegroup233, KeySplitTable35    @ piano
	voice_keysplit voicegroup234, KeySplitTable36    @ piano 2
	voice_keysplit voicegroup235, KeySplitTable37    @ piano octave
	voice_keysplit voicegroup236, KeySplitTable9     @ rhodes 1
	voice_keysplit voicegroup237, KeySplitTable9     @ rhodes 2
	voice_keysplit voicegroup238, KeySplitTable36    @ vibraphone
	voice_keysplit voicegroup239, KeySplitTable38    @ marimba
	voice_keysplit voicegroup240, KeySplitTable39    @ xylophone
	voice_keysplit voicegroup241, KeySplitTable25    @ tubular bell
	voice_keysplit voicegroup242, KeySplitTable36    @ glockenspiel
	voice_keysplit voicegroup243, KeySplitTable38    @ music box
	voice_keysplit voicegroup244, KeySplitTable40    @ drawbar organ
	voice_keysplit voicegroup245, KeySplitTable40    @ jazz organ
	voice_keysplit voicegroup246, KeySplitTable40    @ accordion
	voice_keysplit voicegroup247, KeySplitTable41    @ nylon guitar
	voice_keysplit voicegroup248, KeySplitTable41    @ martin guitar
	voice_keysplit voicegroup249, KeySplitTable32    @ distortion guitar 1
	voice_keysplit voicegroup250, KeySplitTable32    @ distortion guitar 2
	voice_keysplit voicegroup251, KeySplitTable41    @ clean guitar
	voice_keysplit voicegroup252, KeySplitTable42    @ upright bass
	voice_keysplit voicegroup253, KeySplitTable43    @ fingered bass
	voice_directsound 60, 0, JohtoWave_dp_slapbass_c1_16, 255, 0, 255, 192
	voice_keysplit voicegroup254, KeySplitTable44    @ synth bass
	voice_keysplit voicegroup255, KeySplitTable45    @ strings
	voice_keysplit voicegroup256, KeySplitTable46    @ violin
	voice_keysplit voicegroup257, KeySplitTable47    @ cello
	voice_keysplit voicegroup258, KeySplitTable48    @ pizzicato
	voice_keysplit voicegroup259, KeySplitTable40    @ harp
	voice_keysplit voicegroup260, KeySplitTable40    @ timpani
	voice_keysplit voicegroup261, KeySplitTable39    @ trumpets
	voice_keysplit voicegroup262, KeySplitTable47    @ trombones
	voice_keysplit voicegroup263, KeySplitTable49    @ french horn solo
	voice_keysplit voicegroup264, KeySplitTable50    @ french horns
	voice_keysplit voicegroup265, KeySplitTable51    @ oboe
	voice_keysplit voicegroup266, KeySplitTable52    @ clarinet
	voice_keysplit voicegroup267, KeySplitTable53    @ flute
	voice_keysplit voicegroup268, KeySplitTable54    @ bassoon
	voice_keysplit voicegroup269, KeySplitTable55    @ orchestra hit
	voice_keysplit voicegroup270, KeySplitTable38    @ square wave
	voice_keysplit_all voicegroup230				 @ drums
	voice_keysplit_all voicegroup231				 @ taiko drums
	voice_directsound 60, 0, JohtoWave_dp_woodbass_d3_16, 255, 251, 0, 171
	voice_keysplit voicegroup271, KeySplitTable56    @ koto
	voice_directsound 60, 0, JohtoWave_puresquare_50, 255, 242, 40, 211
	voice_directsound 60, 0, JohtoWave_sc88pro_wind, 67, 243, 155, 224
	voice_directsound 60, 0, JohtoWave_dp_explosion, 67, 255, 0, 245
	voice_directsound 60, 0, JohtoWave_sc88pro_square_wave, 255, 250, 0, 171 @ 1 octave too low
	voice_directsound 60, 0, JohtoWave_sc88pro_bubbles, 255, 0, 255, 0
	voice_directsound 60, 0, JohtoWave_puresquare_50, 255, 242, 25, 0  @ also 066 in BATTLE4 and DUNGEON4
	voice_directsound 60, 0, JohtoWave_puresquare_50, 255, 252, 0, 96
	voice_directsound 60, 0, JohtoWave_puresquare_50, 255, 250, 0, 220
	voice_directsound 60, 0, JohtoWave_puresquare_50, 224, 242, 101, 220
	voice_directsound 60, 0, JohtoWave_puresquare_50, 224, 242, 101, 192
	voice_directsound 60, 0, JohtoWave_purenoise, 42, 0, 57, 192
	voice_directsound 60, 0, JohtoWave_purenoise, 240, 242, 0, 192
@	voice_directsound 60, 0, JohtoWave_dp_whistle_c5_16, 255, 246, 78, 192	@ remaining voices wrap around
@	voice_directsound 60, 0, JohtoWave_dp_reverscyn_16, 255, 0, 255, 16		@ to the next voice group, so
@	voice_directsound 60, 0, JohtoWave_dp_org5_c3_16, 255, 167, 235, 171		@ have some dittos
@	voice_directsound 60, 0, JohtoWave_puresquare_37, 80, 234, 191, 220
@	voice_directsound 60, 0, JohtoWave_puresquare_12, 80, 234, 191, 220
@	voice_directsound 60, 0, JohtoWave_dp_orchhitmajor60, 255, 197, 255, 171						@ 60
@	voice_directsound 60, 0, JohtoWave_dp_orchhitminor60, 255, 197, 255, 171						@ 61
@	voice_keysplit_all voicegroup232				 @ synth kick+snare										@ 62
@	voice_keysplit voicegroup216, KeySplitTable27    @ DPPt timpani											@ 63
@	voice_directsound 60, 0, JohtoWave_dp_synbass1_c2_16, 255, 42, 255, 192						@ 64
@	voice_directsound 60, 0, JohtoWave_dp_synbass2_c1_16, 255, 0, 255, 220						@ 65
@	voice_directsound 60, 0, JohtoWave_dp_sawtoothlead60, 255, 197, 255, 171						@ 66
@	voice_keysplit voicegroup272, KeySplitTable57    @ shamisen												@ 67
@	voice_directsound 60, 0, JohtoWave_hg_hyoshigi, 255, 0, 255, 171								@ 68
@	voice_directsound 60, 0, JohtoWave_hg_kodaiko, 255, 0, 255, 171								@ 69
@	voice_directsound 60, 0, JohtoWave_hg_tsuzumi, 255, 0, 255, 171								@ 70
@	voice_directsound 60, 0, JohtoWave_hg_jinglebell, 255, 0, 255, 171							@ 71
@	voice_directsound 60, 0, JohtoWave_hg_hoohclap, 255, 0, 255, 0								@ 72
@	voice_directsound 60, 0, JohtoWave_dp_tenorchoir48, 255, 197, 255, 171						@ 73
@	voice_directsound 60, 0, JohtoWave_dp_sopranochoir60, 255, 197, 255, 171						@ 74
@	voice_directsound 60, 0, JohtoWave_hg_choirc5, 255, 197, 255, 171 @ 1 octave too low			@ 75
@	voice_directsound 60, 0, JohtoWave_dp_reverscyn_16, 255, 197, 255, 171 @ 1 octave too high	@ 76
@	voice_directsound 60, 0, JohtoWave_dp_spearpillarwind60, 255, 0, 255, 32						@ 77
@	voice_directsound 60, 0, JohtoWave_dp_altosax_c3_16, 255, 216, 252, 192						@ 78
@	voice_directsound 60, 0, JohtoWave_dp_synthsnare, 255, 0, 255, 171							@ 79
@	voice_keysplit voicegroup273, KeySplitTable58    @ piano (national park)								@ 80
@	voice_directsound 60, 0, JohtoWave_dp_tom1_16, 255, 0, 255, 32								@ 81
@	voice_keysplit voicegroup219, KeySplitTable29    @ dp trumpets (arceus)									@ 82
@	voice_keysplit voicegroup220, KeySplitTable30    @ dp trombone (arceus)									@ 83

	.align 2
voicegroup230:: @
	voice_directsound 60, 0, JohtoWave_dp_whistle_c5_16, 255, 246, 78, 192
	voice_directsound 60, 0, JohtoWave_dp_reverscyn_16, 255, 0, 255, 16
	voice_directsound 60, 0, JohtoWave_dp_org5_c3_16, 255, 167, 235, 171
	voice_directsound 60, 0, JohtoWave_puresquare_37, 80, 234, 191, 220
	voice_directsound 60, 0, JohtoWave_puresquare_12, 80, 234, 191, 220
	voice_directsound 60, 0, JohtoWave_dp_orchhitmajor60, 255, 197, 255, 171
	voice_directsound 60, 0, JohtoWave_dp_orchhitminor60, 255, 197, 255, 171
	voice_keysplit_all voicegroup232				 @ synth kick+snare
	voice_keysplit voicegroup216, KeySplitTable27    @ DPPt timpani
	voice_directsound 60, 0, JohtoWave_dp_synbass1_c2_16, 255, 42, 255, 192
	voice_directsound 60, 0, JohtoWave_dp_synbass2_c1_16, 255, 0, 255, 220
	voice_directsound 60, 0, JohtoWave_dp_sawtoothlead60, 255, 197, 255, 171
	voice_keysplit voicegroup272, KeySplitTable57    @ shamisen
	voice_directsound 60, 0, JohtoWave_hg_hyoshigi, 255, 0, 255, 171
	voice_directsound 60, 0, JohtoWave_hg_kodaiko, 255, 0, 255, 171
	voice_directsound 60, 0, JohtoWave_hg_tsuzumi, 255, 0, 255, 171
	voice_directsound 60, 0, JohtoWave_hg_jinglebell, 255, 0, 255, 171
	voice_directsound 60, 0, JohtoWave_hg_hoohclap, 255, 0, 255, 0
	voice_directsound 60, 0, JohtoWave_dp_tenorchoir48, 255, 197, 255, 171
	voice_directsound 60, 0, JohtoWave_dp_sopranochoir60, 255, 197, 255, 171
	voice_directsound 60, 0, JohtoWave_hg_choirc5, 255, 197, 255, 171 @ 1 octave too low
	voice_directsound 60, 0, JohtoWave_dp_reverscyn_16, 255, 197, 255, 171 @ 1 octave too high
	voice_directsound 60, 0, JohtoWave_dp_spearpillarwind60, 255, 0, 255, 32
	voice_directsound 60, 0, JohtoWave_dp_altosax_c3_16, 255, 216, 252, 192
	voice_directsound 60, 0, JohtoWave_dp_synthsnare, 255, 0, 255, 171
	voice_keysplit voicegroup273, KeySplitTable58    @ piano (national park)
	voice_directsound 60, 0, JohtoWave_dp_tom1_16, 255, 0, 255, 32
	voice_keysplit voicegroup219, KeySplitTable29    @ dp trumpets (arceus)
	voice_keysplit voicegroup220, KeySplitTable30    @ dp trombone (arceus)
	voice_directsound 60, 64, JohtoWave_dp_handclup1, 255, 0, 227, 171
	voice_directsound 60, 64, JohtoWave_dp_sne2_loop, 255, 255, 191, 171
	voice_directsound 48, 64, JohtoWave_dp_reverscyn_16, 2, 0, 227, 171
	voice_directsound 60, 64, JohtoWave_dp_bass2, 255, 0, 227, 171
	voice_directsound 61, 64, JohtoWave_dp_bass2, 255, 0, 227, 171
	voice_directsound 60, 64, JohtoWave_dp_808snare_16, 255, 220, 0, 171
	voice_directsound 60, 64, JohtoWave_dp_bassdr2_16, 255, 0, 255, 171
	voice_directsound 60, 64, JohtoWave_dp_bassdr1, 255, 0, 227, 171
	voice_directsound 61, 58, JohtoWave_dp_rim1_roop, 255, 220, 0, 171
	voice_directsound 60, 64, JohtoWave_dp_oct_snare_16, 255, 0, 255, 171
	voice_directsound 60, 70, JohtoWave_dp_053clap, 255, 0, 227, 171
	voice_directsound 60, 64, JohtoWave_dp_093snare, 255, 226, 127, 171
	voice_directsound 60, 30, JohtoWave_hg_135tom, 255, 0, 255, 171
	voice_directsound 60, 80, JohtoWave_hg_062chh, 255, 242, 0, 171
	voice_directsound 60, 40, JohtoWave_hg_137tom, 255, 0, 255, 171
	voice_directsound 61, 40, JohtoWave_hg_137tom, 255, 0, 255, 171
	voice_directsound 60, 50, JohtoWave_hg_138tom, 255, 0, 255, 171
	voice_directsound 60, 80, JohtoWave_hg_063ohh, 255, 241, 0, 171
	voice_directsound 60, 100, JohtoWave_hg_136tom, 255, 0, 255, 171
	voice_directsound 60, 64, JohtoWave_hg_033orccym, 255, 246, 0, 214
	voice_directsound 57, 64, JohtoWave_hg_032crash, 255, 242, 0, 214
	voice_directsound 58, 64, JohtoWave_hg_032crash, 255, 242, 0, 214
	voice_directsound 59, 64, JohtoWave_hg_032crash, 255, 242, 0, 214
	voice_directsound 59, 20, JohtoWave_hg_022china, 255, 250, 0, 224
	voice_directsound 60, 30, JohtoWave_dp_ridecap, 255, 250, 0, 210
	voice_directsound 60, 58, JohtoWave_dp_tambourine_16, 255, 0, 255, 171
	voice_directsound 60, 84, JohtoWave_hg_114splash, 255, 250, 0, 171
	voice_directsound 60, 110, JohtoWave_hg_031cowbl, 255, 0, 255, 171
	voice_directsound 60, 36, JohtoWave_hg_032crash, 255, 248, 0, 214
	voice_directsound 61, 102, JohtoWave_hg_032crash, 255, 248, 0, 214
	voice_directsound 60, 86, JohtoWave_dp_ridecynbal, 255, 250, 0, 214
	voice_directsound 60, 90, JohtoWave_dp_016bongo, 255, 0, 255, 171
	voice_directsound 57, 90, JohtoWave_dp_016bongo, 255, 0, 255, 171
	voice_directsound 60, 20, JohtoWave_dp_mute_conga_16, 255, 0, 255, 171
	voice_directsound 60, 24, JohtoWave_dp_060conga, 255, 0, 255, 171
	voice_directsound 57, 26, JohtoWave_dp_060conga, 255, 0, 255, 171
	voice_directsound 58, 26, JohtoWave_dp_060conga, 255, 0, 255, 171
	voice_directsound 59, 26, JohtoWave_dp_060conga, 255, 0, 255, 171
	voice_directsound 60, 26, JohtoWave_dp_cabassa_16, 255, 242, 127, 171
	voice_directsound 60, 105, JohtoWave_dp_mute_conga_16, 255, 0, 255, 171
	voice_directsound 60, 105, JohtoWave_dp_060conga, 255, 0, 255, 171

	.align 2
voicegroup231:: @
	voice_directsound 63, 105, JohtoWave_dp_060conga, 255, 0, 255, 171
	voice_directsound 64, 105, JohtoWave_dp_060conga, 255, 0, 255, 171
	voice_directsound 65, 105, JohtoWave_dp_060conga, 255, 0, 255, 171
	voice_directsound 66, 105, JohtoWave_dp_060conga, 255, 0, 255, 171
	voice_directsound 67, 105, JohtoWave_dp_060conga, 255, 0, 255, 171
	voice_directsound 68, 105, JohtoWave_dp_060conga, 255, 0, 255, 171
	voice_directsound 60, 20, JohtoWave_dp_sheiker, 255, 242, 127, 171
	voice_directsound 61, 20, JohtoWave_dp_sheiker, 255, 242, 127, 171
	voice_directsound 60, 105, JohtoWave_dp_sheiker, 255, 242, 127, 171
	voice_directsound 61, 105, JohtoWave_dp_sheiker, 255, 242, 127, 171
	voice_directsound 60, 44, JohtoWave_dp_triangle_16, 255, 197, 0, 32
	voice_directsound 60, 44, JohtoWave_dp_triangle_16, 255, 248, 0, 192
	voice_directsound 24, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 25, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 26, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 27, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 28, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 29, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 30, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 31, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 32, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 33, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 34, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 35, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 36, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 37, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 38, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 39, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 40, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 41, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 42, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 43, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 44, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 45, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 46, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 47, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 48, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 49, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 50, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 51, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 52, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 53, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 54, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 55, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 56, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 57, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 58, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 59, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 60, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 61, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 62, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 63, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 64, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 65, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 66, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 67, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 68, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 69, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 70, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 71, 40, JohtoWave_hg_128jdruml, 255, 0, 227, 171
	voice_directsound 60, 40, JohtoWave_hg_129jdrumm, 255, 0, 227, 171
	voice_directsound 61, 40, JohtoWave_hg_129jdrumm, 255, 0, 227, 171
	voice_directsound 62, 40, JohtoWave_hg_129jdrumm, 255, 0, 227, 171
	voice_directsound 63, 40, JohtoWave_hg_129jdrumm, 255, 0, 227, 171
	voice_directsound 64, 40, JohtoWave_hg_129jdrumm, 255, 0, 227, 171
	voice_directsound 65, 40, JohtoWave_hg_129jdrumm, 255, 0, 227, 171
	voice_directsound 66, 40, JohtoWave_hg_129jdrumm, 255, 0, 227, 171
	voice_directsound 67, 40, JohtoWave_hg_129jdrumm, 255, 0, 227, 171
	voice_directsound 68, 40, JohtoWave_hg_129jdrumm, 255, 0, 227, 171
	voice_directsound 69, 40, JohtoWave_hg_129jdrumm, 255, 0, 227, 171
	voice_directsound 70, 40, JohtoWave_hg_129jdrumm, 255, 0, 227, 171
	voice_directsound 71, 40, JohtoWave_hg_129jdrumm, 255, 0, 227, 171
	voice_directsound 60, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 61, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 62, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 63, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 64, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 65, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 66, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 67, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 68, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 69, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 70, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 71, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 72, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 73, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 74, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 75, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 76, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 77, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 78, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 79, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171


	.align 2
voicegroup232:: @
	voice_directsound 80, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 81, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 82, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 83, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 84, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 85, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 86, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 87, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 88, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 89, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 90, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 91, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 92, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 93, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 94, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 95, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 96, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 97, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 98, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 99, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 100, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 101, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 102, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 103, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 104, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 105, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 106, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 107, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 108, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 109, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 110, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 111, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 112, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 113, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 114, 40, JohtoWave_hg_130jdrumh, 255, 0, 227, 171
	voice_directsound 127, 64, JohtoWave_dp_clean_gt_c3_16, 255, 246, 0, 171
	voice_directsound 60, 64, JohtoWave_dp_synthkick, 255, 0, 255, 171
	voice_directsound 61, 64, JohtoWave_dp_synthkick, 255, 0, 255, 171
	voice_directsound 60, 64, JohtoWave_dp_synthsnare, 255, 0, 255, 171

	.align 2
voicegroup233:: @
	voice_directsound 60, 0, JohtoWave_hg_051pnoc2, 255, 249, 0, 224
	voice_directsound 60, 0, JohtoWave_hg_052pnoc3, 255, 249, 0, 224
	voice_directsound 60, 0, JohtoWave_hg_053pnoc4, 255, 249, 0, 205
	voice_directsound 60, 0, JohtoWave_hg_054pnoc5, 255, 248, 0, 205
	voice_directsound 60, 0, JohtoWave_hg_055pnoc6, 255, 247, 0, 205

	.align 2
voicegroup234:: @
	voice_directsound 60, 0, JohtoWave_hg_005pnoffc4, 255, 249, 0, 171
	voice_directsound 60, 0, JohtoWave_hg_006pnoffc5, 255, 249, 0, 171

	.align 2
voicegroup235:: @
	voice_directsound 60, 0, JohtoWave_hg_082octpnoc2, 255, 249, 0, 205
	voice_directsound 60, 0, JohtoWave_hg_083octpnoc3, 255, 249, 0, 205
	voice_directsound 60, 0, JohtoWave_hg_084octpnoc4, 255, 249, 0, 205
	voice_directsound 60, 0, JohtoWave_hg_085octpnoc5, 255, 249, 0, 205

	.align 2
voicegroup236:: @
	voice_directsound 60, 0, JohtoWave_hg_043rhodc4, 255, 250, 0, 210
	voice_directsound 60, 0, JohtoWave_hg_044rhodc5, 255, 250, 0, 210

	.align 2
voicegroup237:: @
	voice_directsound 60, 0, JohtoWave_hg_043rhodc4, 255, 250, 0, 32
	voice_directsound 60, 0, JohtoWave_hg_044rhodc5, 255, 250, 0, 32

	.align 2
voicegroup238:: @
	voice_directsound 60, 0, JohtoWave_hg_148vibrc4, 255, 246, 0, 192
	voice_directsound 60, 0, JohtoWave_hg_149vibrc5, 255, 246, 0, 205

	.align 2
voicegroup239:: @
	voice_directsound 60, 0, JohtoWave_hg_068marimc4, 255, 246, 0, 214
	voice_directsound 60, 0, JohtoWave_hg_069marimc5, 255, 246, 0, 214
	voice_directsound 60, 0, JohtoWave_hg_070marimc6, 255, 246, 0, 214

	.align 2
voicegroup240:: @
	voice_directsound 60, 0, JohtoWave_hg_156xylo1c4, 255, 248, 25, 192
	voice_directsound 60, 0, JohtoWave_hg_155xylo1a4, 255, 248, 25, 192
	voice_directsound 60, 0, JohtoWave_hg_157xylo1f5, 255, 248, 57, 192

	.align 2
voicegroup241:: @
	voice_directsound 60, 0, JohtoWave_hg_147tbellg4, 255, 248, 25, 205
	voice_directsound 60, 0, JohtoWave_hg_146tbellc5, 255, 248, 25, 205

	.align 2
voicegroup242:: @
	voice_directsound 60, 0, JohtoWave_hg_049glocknc4, 255, 248, 2, 205
	voice_directsound 60, 0, JohtoWave_hg_050glocknc5, 255, 248, 2, 205

	.align 2
voicegroup243:: @
	voice_directsound 60, 0, JohtoWave_hg_071musboxc4, 255, 246, 0, 205
	voice_directsound 60, 0, JohtoWave_hg_072musboxc5, 255, 246, 0, 205
	voice_directsound 60, 0, JohtoWave_hg_073musboxc6, 255, 246, 0, 205

	.align 2
voicegroup244:: @
	voice_directsound 60, 0, JohtoWave_hg_038drawbc3, 255, 197, 227, 205
	voice_directsound 60, 0, JohtoWave_hg_039drawbc4, 255, 0, 255, 205
	voice_directsound 60, 0, JohtoWave_hg_040drawbc5, 255, 0, 255, 205

	.align 2
voicegroup245:: @
	voice_directsound 60, 0, JohtoWave_hg_091jazorgc3, 255, 0, 255, 205
	voice_directsound 60, 0, JohtoWave_hg_092jazorgc4, 255, 0, 255, 205
	voice_directsound 60, 0, JohtoWave_hg_093jazorgc5, 255, 0, 255, 205

	.align 2
voicegroup246:: @
	voice_directsound 60, 0, JohtoWave_hg_002accorc3, 255, 0, 217, 192
	voice_directsound 60, 0, JohtoWave_hg_003accorc4, 255, 0, 217, 192
	voice_directsound 60, 0, JohtoWave_hg_004accorc5, 254, 197, 217, 192

	.align 2
voicegroup247:: @
	voice_directsound 60, 0, JohtoWave_hg_077nylong2, 255, 251, 6, 205
	voice_directsound 60, 0, JohtoWave_hg_078nylong3, 255, 251, 6, 205
	voice_directsound 60, 0, JohtoWave_hg_076nylone4, 255, 251, 6, 205
	voice_directsound 60, 0, JohtoWave_hg_075nylonc5, 255, 251, 6, 205

	.align 2
voicegroup248:: @
	voice_directsound 60, 0, JohtoWave_hg_117marting2, 255, 251, 14, 192
	voice_directsound 60, 0, JohtoWave_hg_118marting3, 255, 251, 14, 192
	voice_directsound 60, 0, JohtoWave_hg_116martine4, 255, 251, 14, 192
	voice_directsound 60, 0, JohtoWave_hg_115martinc5, 255, 251, 14, 192

	.align 2
voicegroup249:: @
	voice_directsound 60, 0, JohtoWave_dp_disgt_e1_16, 255, 253, 0, 32
	voice_directsound 60, 0, JohtoWave_dp_disgt_c2_16, 255, 253, 0, 32
	voice_directsound 60, 0, JohtoWave_dp_disgt_e3_16, 255, 253, 0, 32
	voice_directsound 60, 0, JohtoWave_dp_disgt_e4_16, 255, 253, 0, 32

	.align 2
voicegroup250:: @
	voice_directsound 60, 0, JohtoWave_dp_disgt_e1_16, 255, 253, 0, 171
	voice_directsound 60, 0, JohtoWave_dp_disgt_c2_16, 255, 253, 0, 171
	voice_directsound 60, 0, JohtoWave_dp_disgt_e3_16, 255, 253, 0, 171
	voice_directsound 60, 0, JohtoWave_dp_disgt_e4_16, 255, 253, 0, 171

	.align 2
voicegroup251:: @
	voice_directsound 60, 0, JohtoWave_hg_029cleang2, 255, 246, 0, 171
	voice_directsound 60, 0, JohtoWave_hg_030cleang3, 255, 246, 0, 171
	voice_directsound 60, 0, JohtoWave_hg_028cleane4, 255, 246, 0, 171
	voice_directsound 60, 0, JohtoWave_hg_027cleanc5, 255, 246, 0, 171

	.align 2
voicegroup252:: @
	voice_directsound 60, 0, JohtoWave_hg_000uprigc2, 255, 251, 0, 192
	voice_directsound 60, 0, JohtoWave_hg_001uprigc3, 255, 251, 0, 192

	.align 2
voicegroup253:: @
	voice_directsound 60, 0, JohtoWave_hg_041ampega2, 255, 234, 159, 192
	voice_directsound 60, 0, JohtoWave_hg_042ampega3, 255, 234, 159, 192

	.align 2
voicegroup254:: @
	voice_directsound 60, 0, JohtoWave_hg_123elastkc2, 255, 42, 227, 171
	voice_directsound 60, 0, JohtoWave_hg_124elastkc3, 255, 42, 227, 171

	.align 2
voicegroup255:: @
	voice_directsound 60, 0, JohtoWave_hg_120str1c4, 255, 242, 191, 192
	voice_directsound 60, 0, JohtoWave_hg_119str1a4, 255, 242, 191, 192
	voice_directsound 60, 0, JohtoWave_hg_122str1f5, 254, 242, 191, 192
	voice_directsound 60, 0, JohtoWave_hg_121str1c6, 254, 242, 191, 192

	.align 2
voicegroup256:: @
	voice_directsound 60, 0, JohtoWave_hg_152violne4, 254, 242, 255, 205
	voice_directsound 60, 0, JohtoWave_hg_151violnc5, 254, 246, 255, 205
	voice_directsound 60, 0, JohtoWave_hg_150violna5, 254, 246, 255, 205

	.align 2
voicegroup257:: @
	voice_directsound 60, 0, JohtoWave_hg_021cellog2, 254, 242, 255, 205
	voice_directsound 60, 0, JohtoWave_hg_020celloe3, 254, 246, 255, 205
	voice_directsound 60, 0, JohtoWave_hg_019celloc4, 254, 246, 255, 205

	.align 2
voicegroup258:: @
	voice_directsound 60, 0, JohtoWave_hg_102pizzg2, 255, 242, 25, 205
	voice_directsound 60, 0, JohtoWave_hg_100pizze3, 255, 242, 25, 205
	voice_directsound 60, 0, JohtoWave_hg_099pizzc4, 255, 242, 25, 205
	voice_directsound 60, 0, JohtoWave_hg_098pizza4, 255, 242, 25, 205
	voice_directsound 60, 0, JohtoWave_hg_101pizzf5, 255, 239, 25, 205

	.align 2
voicegroup259:: @
	voice_directsound 60, 0, JohtoWave_hg_058harpc3, 255, 248, 0, 205
	voice_directsound 60, 0, JohtoWave_hg_059harpc4, 255, 246, 0, 205
	voice_directsound 60, 0, JohtoWave_hg_060harpc5, 255, 242, 0, 205

	.align 2
voicegroup260:: @
	voice_directsound 60, 0, JohtoWave_hg_133timpg3, 255, 251, 25, 192
	voice_directsound 60, 0, JohtoWave_hg_132timpc4, 255, 251, 25, 192
	voice_directsound 60, 0, JohtoWave_hg_134timpg4, 255, 251, 25, 192

	.align 2
voicegroup261:: @
	voice_directsound 60, 0, JohtoWave_hg_144tptc4, 255, 242, 191, 205
	voice_directsound 60, 0, JohtoWave_hg_143tpta4, 255, 242, 191, 205
	voice_directsound 60, 0, JohtoWave_hg_145tptg5, 255, 234, 191, 205

	.align 2
voicegroup262:: @
	voice_directsound 60, 0, JohtoWave_hg_142tbng2, 255, 242, 159, 205
	voice_directsound 60, 0, JohtoWave_hg_141tbne3, 255, 242, 159, 205
	voice_directsound 60, 0, JohtoWave_hg_140tbnc4, 255, 242, 159, 205

	.align 2
voicegroup263:: @
	voice_directsound 60, 0, JohtoWave_hg_016fhsolof3, 255, 0, 252, 192
	voice_directsound 60, 0, JohtoWave_hg_015fhsolod4, 255, 0, 252, 192
	voice_directsound 60, 0, JohtoWave_hg_014fhsolob4, 255, 0, 252, 192

	.align 2
voicegroup264:: @
	voice_directsound 60, 0, JohtoWave_hg_048fhnsf3, 255, 216, 219, 205
	voice_directsound 60, 0, JohtoWave_hg_047fhnsd4, 255, 216, 219, 205
	voice_directsound 60, 0, JohtoWave_hg_046fhnsb4, 255, 216, 255, 205

	.align 2
voicegroup265:: @
	voice_directsound 60, 0, JohtoWave_hg_081oboee4, 255, 242, 191, 214
	voice_directsound 60, 0, JohtoWave_hg_080oboec5, 255, 242, 191, 214
	voice_directsound 60, 0, JohtoWave_hg_079oboea5, 255, 242, 191, 214

	.align 2
voicegroup266:: @
	voice_directsound 60, 0, JohtoWave_hg_025clarig3, 255, 242, 127, 214
	voice_directsound 60, 0, JohtoWave_hg_024clarie4, 255, 242, 127, 214
	voice_directsound 60, 0, JohtoWave_hg_023claric5, 255, 242, 127, 214

	.align 2
voicegroup267:: @
	voice_directsound 60, 0, JohtoWave_hg_095flt1c4, 255, 246, 159, 192
	voice_directsound 60, 0, JohtoWave_hg_094flt1a4, 255, 246, 127, 192
	voice_directsound 60, 0, JohtoWave_hg_097flt1f5, 255, 246, 127, 192
	voice_directsound 60, 0, JohtoWave_hg_096flt1c6, 255, 246, 78, 192

	.align 2
voicegroup268:: @
	voice_directsound 60, 0, JohtoWave_hg_012bsne2, 255, 242, 127, 214
	voice_directsound 60, 0, JohtoWave_hg_011bsnc3, 255, 242, 127, 214
	voice_directsound 60, 0, JohtoWave_hg_010bsna3, 255, 242, 127, 214

	.align 2
voicegroup269:: @
	voice_directsound 60, 0, JohtoWave_hg_086orchitc4, 255, 248, 25, 205
	voice_directsound 60, 0, JohtoWave_hg_087orchitc5, 255, 248, 25, 205
	voice_directsound 60, 0, JohtoWave_hg_089orchitg5, 255, 248, 25, 205
	voice_directsound 60, 0, JohtoWave_hg_088orchitc6, 255, 248, 25, 205

	.align 2
voicegroup270:: @
	voice_directsound 60, 0, JohtoWave_hg_125squarc4, 255, 242, 191, 171
	voice_directsound 60, 0, JohtoWave_hg_126squarc5, 255, 242, 191, 171
	voice_directsound 60, 0, JohtoWave_hg_127squarc6, 255, 234, 191, 171

	.align 2
voicegroup271:: @
	voice_directsound 60, 0, JohtoWave_hg_067kotoe3, 255, 246, 0, 192
	voice_directsound 60, 0, JohtoWave_hg_066kotoc4, 255, 246, 0, 192
	voice_directsound 60, 0, JohtoWave_hg_065kotoa4, 255, 246, 0, 192

	.align 2
voicegroup272:: @
	voice_directsound 60, 0, JohtoWave_hg_shamisend3, 255, 250, 0, 205
	voice_directsound 60, 0, JohtoWave_hg_shamisenas3, 255, 248, 0, 205
	voice_directsound 60, 0, JohtoWave_hg_shamiseng4, 255, 247, 0, 205

	.align 2
voicegroup273:: @
	voice_directsound 60, 0, JohtoWave_hg_pno4c2, 255, 249, 0, 224
	voice_directsound 60, 0, JohtoWave_hg_pno4a2, 255, 249, 0, 224
	voice_directsound 60, 0, JohtoWave_hg_pno4f3, 255, 249, 0, 205
	voice_directsound 60, 0, JohtoWave_hg_pno4d4, 255, 248, 0, 205
	voice_directsound 60, 0, JohtoWave_hg_pno4b4, 255, 247, 0, 205
	voice_directsound 60, 0, JohtoWave_hg_pno4g5, 255, 247, 0, 205
	voice_directsound 60, 0, JohtoWave_hg_pno4e6, 255, 247, 0, 205

@ Due to the way mks4agb (Nintendo's tool) works, key split table labels can
@ appear before the actual start of the key split table data. If you look at
@ the first keysplit table (keysplit_piano), you'll notice it's offset backwards
@ by 36 bytes. This is because the key split tables don't map instruments
@ for the entire note range (0-127)--they only map subsets, and the upper
@ and lower ranges aren't necessarily 0 or 127.
@
@ For example if a key split table maps an note range of 10-20, then the key
@ split table label will be offset 10 bytes before the actual key split data
@ begins. Therefore, the notes naturally map to the key split table without
@ any extra offset calculation.





.set KeySplitTable5, . - 36
	.byte 0  @ 36
	.byte 0  @ 37
	.byte 0  @ 38
	.byte 0  @ 39
	.byte 0  @ 40
	.byte 0  @ 41
	.byte 0  @ 42
	.byte 0  @ 43
	.byte 0  @ 44
	.byte 0  @ 45
	.byte 0  @ 46
	.byte 0  @ 47
	.byte 0  @ 48
	.byte 0  @ 49
	.byte 0  @ 50
	.byte 0  @ 51
	.byte 0  @ 52
	.byte 0  @ 53
	.byte 0  @ 54
	.byte 0  @ 55
	.byte 0  @ 56
	.byte 0  @ 57
	.byte 0  @ 58
	.byte 0  @ 59
	.byte 0  @ 60
	.byte 0  @ 61
	.byte 0  @ 62
	.byte 0  @ 63
	.byte 0  @ 64
	.byte 0  @ 65
	.byte 1  @ 66
	.byte 1  @ 67
	.byte 1  @ 68
	.byte 1  @ 69
	.byte 1  @ 70
	.byte 1  @ 71
	.byte 1  @ 72
	.byte 1  @ 73
	.byte 1  @ 74
	.byte 1  @ 75
	.byte 1  @ 76
	.byte 1  @ 77
	.byte 1  @ 78
	.byte 1  @ 79
	.byte 1  @ 80
	.byte 1  @ 81
	.byte 1  @ 82
	.byte 1  @ 83
	.byte 1  @ 84
	.byte 1  @ 85
	.byte 1  @ 86
	.byte 1  @ 87
	.byte 1  @ 88
	.byte 1  @ 89
	.byte 1  @ 90
	.byte 1  @ 91
	.byte 1  @ 92
	.byte 1  @ 93
	.byte 1  @ 94
	.byte 1  @ 95
	.byte 1  @ 96
	.byte 1  @ 97
	.byte 1  @ 98
	.byte 1  @ 99
	.byte 1  @ 100
	.byte 1  @ 101
	.byte 1  @ 102
	.byte 1  @ 103
	.byte 1  @ 104
	.byte 1  @ 105
	.byte 1  @ 106
	.byte 1  @ 107

.set KeySplitTable6, . - 0    @ | 43 | 57 | 64 | 71 | 76 | 83 | 88
	.byte 0  @  0
	.byte 0  @  1
	.byte 0  @  2
	.byte 0  @  3
	.byte 0  @  4
	.byte 0  @  5
	.byte 0  @  6
	.byte 0  @  7
	.byte 0  @  8
	.byte 0  @  9
	.byte 0  @ 10
	.byte 0  @ 11
	.byte 0  @ 12
	.byte 0  @ 13
	.byte 0  @ 14
	.byte 0  @ 15
	.byte 0  @ 16
	.byte 0  @ 17
	.byte 0  @ 18
	.byte 0  @ 19
	.byte 0  @ 20
	.byte 0  @ 21
	.byte 0  @ 22
	.byte 0  @ 23
	.byte 0  @ 24
	.byte 0  @ 25
	.byte 0  @ 26
	.byte 0  @ 27
	.byte 0  @ 28
	.byte 0  @ 29
	.byte 0  @ 30
	.byte 0  @ 31
	.byte 0  @ 32
	.byte 0  @ 33
	.byte 0  @ 34
	.byte 0  @ 35
	.byte 0  @ 36
	.byte 0  @ 37
	.byte 0  @ 38
	.byte 0  @ 39
	.byte 0  @ 40
	.byte 0  @ 41
	.byte 0  @ 42
	.byte 0  @ 43
	.byte 1  @ 44
	.byte 1  @ 45
	.byte 1  @ 46
	.byte 1  @ 47
	.byte 1  @ 48
	.byte 1  @ 49
	.byte 1  @ 50
	.byte 1  @ 51
	.byte 1  @ 52
	.byte 1  @ 53
	.byte 1  @ 54
	.byte 1  @ 55
	.byte 1  @ 56
	.byte 1  @ 57
	.byte 2  @ 58
	.byte 2  @ 59
	.byte 2  @ 60
	.byte 2  @ 61
	.byte 2  @ 62
	.byte 2  @ 63
	.byte 2  @ 64
	.byte 3  @ 65
	.byte 3  @ 66
	.byte 3  @ 67
	.byte 3  @ 68
	.byte 3  @ 69
	.byte 3  @ 70
	.byte 3  @ 71
	.byte 4  @ 72
	.byte 4  @ 73
	.byte 4  @ 74
	.byte 4  @ 75
	.byte 4  @ 76
	.byte 5  @ 77
	.byte 5  @ 78
	.byte 5  @ 79
	.byte 5  @ 80
	.byte 5  @ 81
	.byte 5  @ 82
	.byte 5  @ 83
	.byte 6  @ 84
	.byte 6  @ 85
	.byte 6  @ 86
	.byte 6  @ 87
	.byte 6  @ 88
	.byte 7  @ 89
	.byte 7  @ 90
	.byte 7  @ 91
	.byte 7  @ 92
	.byte 7  @ 93
	.byte 7  @ 94
	.byte 7  @ 95
	.byte 7  @ 96
	.byte 7  @ 97
	.byte 7  @ 98
	.byte 7  @ 99
	.byte 7  @ 100
	.byte 7  @ 101
	.byte 7  @ 102
	.byte 7  @ 103
	.byte 7  @ 104
	.byte 7  @ 105
	.byte 7  @ 106
	.byte 7  @ 107
	.byte 7  @ 108
	.byte 7  @ 109
	.byte 7  @ 110
	.byte 7  @ 111
	.byte 7  @ 112
	.byte 7  @ 113
	.byte 7  @ 114
	.byte 7  @ 115
	.byte 7  @ 116
	.byte 7  @ 117
	.byte 7  @ 118
	.byte 7  @ 119
	.byte 7  @ 120
	.byte 7  @ 121
	.byte 7  @ 122
	.byte 7  @ 123
	.byte 7  @ 124
	.byte 7  @ 125
	.byte 7  @ 126
	.byte 7  @ 127

.set KeySplitTable7, . - 0    @ | 30
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 1 @ 31
	.byte 1 @ 32
	.byte 1 @ 33
	.byte 1 @ 34
	.byte 1 @ 35
	.byte 1 @ 36
	.byte 1 @ 37
	.byte 1 @ 38
	.byte 1 @ 39
	.byte 1 @ 40
	.byte 1 @ 41
	.byte 1 @ 42
	.byte 1 @ 43
	.byte 1 @ 44
	.byte 1 @ 45
	.byte 1 @ 46
	.byte 1 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 1 @ 63
	.byte 1 @ 64
	.byte 1 @ 65
	.byte 1 @ 66
	.byte 1 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 1 @ 79
	.byte 1 @ 80
	.byte 1 @ 81
	.byte 1 @ 82
	.byte 1 @ 83
	.byte 1 @ 84
	.byte 1 @ 85
	.byte 1 @ 86
	.byte 1 @ 87
	.byte 1 @ 88
	.byte 1 @ 89
	.byte 1 @ 90
	.byte 1 @ 91
	.byte 1 @ 92
	.byte 1 @ 93
	.byte 1 @ 94
	.byte 1 @ 95
	.byte 1 @ 96
	.byte 1 @ 97
	.byte 1 @ 98
	.byte 1 @ 99
	.byte 1 @ 100
	.byte 1 @ 101
	.byte 1 @ 102
	.byte 1 @ 103
	.byte 1 @ 104
	.byte 1 @ 105
	.byte 1 @ 106
	.byte 1 @ 107
	.byte 1 @ 108
	.byte 1 @ 109
	.byte 1 @ 110
	.byte 1 @ 111
	.byte 1 @ 112
	.byte 1 @ 113
	.byte 1 @ 114
	.byte 1 @ 115
	.byte 1 @ 116
	.byte 1 @ 117
	.byte 1 @ 118
	.byte 1 @ 119
	.byte 1 @ 120
	.byte 1 @ 121
	.byte 1 @ 122
	.byte 1 @ 123
	.byte 1 @ 124
	.byte 1 @ 125
	.byte 1 @ 126
	.byte 1 @ 127

.set KeySplitTable8, . - 0    @ | 54
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 1 @ 63
	.byte 1 @ 64
	.byte 1 @ 65
	.byte 1 @ 66
	.byte 1 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 1 @ 79
	.byte 1 @ 80
	.byte 1 @ 81
	.byte 1 @ 82
	.byte 1 @ 83
	.byte 1 @ 84
	.byte 1 @ 85
	.byte 1 @ 86
	.byte 1 @ 87
	.byte 1 @ 88
	.byte 1 @ 89
	.byte 1 @ 90
	.byte 1 @ 91
	.byte 1 @ 92
	.byte 1 @ 93
	.byte 1 @ 94
	.byte 1 @ 95
	.byte 1 @ 96
	.byte 1 @ 97
	.byte 1 @ 98
	.byte 1 @ 99
	.byte 1 @ 100
	.byte 1 @ 101
	.byte 1 @ 102
	.byte 1 @ 103
	.byte 1 @ 104
	.byte 1 @ 105
	.byte 1 @ 106
	.byte 1 @ 107
	.byte 1 @ 108
	.byte 1 @ 109
	.byte 1 @ 110
	.byte 1 @ 111
	.byte 1 @ 112
	.byte 1 @ 113
	.byte 1 @ 114
	.byte 1 @ 115
	.byte 1 @ 116
	.byte 1 @ 117
	.byte 1 @ 118
	.byte 1 @ 119
	.byte 1 @ 120
	.byte 1 @ 121
	.byte 1 @ 122
	.byte 1 @ 123
	.byte 1 @ 124
	.byte 1 @ 125
	.byte 1 @ 126
	.byte 1 @ 127

.set KeySplitTable9, . - 0    @ | 55
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 1 @ 63
	.byte 1 @ 64
	.byte 1 @ 65
	.byte 1 @ 66
	.byte 1 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 1 @ 79
	.byte 1 @ 80
	.byte 1 @ 81
	.byte 1 @ 82
	.byte 1 @ 83
	.byte 1 @ 84
	.byte 1 @ 85
	.byte 1 @ 86
	.byte 1 @ 87
	.byte 1 @ 88
	.byte 1 @ 89
	.byte 1 @ 90
	.byte 1 @ 91
	.byte 1 @ 92
	.byte 1 @ 93
	.byte 1 @ 94
	.byte 1 @ 95
	.byte 1 @ 96
	.byte 1 @ 97
	.byte 1 @ 98
	.byte 1 @ 99
	.byte 1 @ 100
	.byte 1 @ 101
	.byte 1 @ 102
	.byte 1 @ 103
	.byte 1 @ 104
	.byte 1 @ 105
	.byte 1 @ 106
	.byte 1 @ 107
	.byte 1 @ 108
	.byte 1 @ 109
	.byte 1 @ 110
	.byte 1 @ 111
	.byte 1 @ 112
	.byte 1 @ 113
	.byte 1 @ 114
	.byte 1 @ 115
	.byte 1 @ 116
	.byte 1 @ 117
	.byte 1 @ 118
	.byte 1 @ 119
	.byte 1 @ 120
	.byte 1 @ 121
	.byte 1 @ 122
	.byte 1 @ 123
	.byte 1 @ 124
	.byte 1 @ 125
	.byte 1 @ 126
	.byte 1 @ 127

.set KeySplitTable10, . - 0    @ | 43 | 57
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 1 @ 44
	.byte 1 @ 45
	.byte 1 @ 46
	.byte 1 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 2 @ 58
	.byte 2 @ 59
	.byte 2 @ 60
	.byte 2 @ 61
	.byte 2 @ 62
	.byte 2 @ 63
	.byte 2 @ 64
	.byte 2 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 2 @ 70
	.byte 2 @ 71
	.byte 2 @ 72
	.byte 2 @ 73
	.byte 2 @ 74
	.byte 2 @ 75
	.byte 2 @ 76
	.byte 2 @ 77
	.byte 2 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 2 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 2 @ 96
	.byte 2 @ 97
	.byte 2 @ 98
	.byte 2 @ 99
	.byte 2 @ 100
	.byte 2 @ 101
	.byte 2 @ 102
	.byte 2 @ 103
	.byte 2 @ 104
	.byte 2 @ 105
	.byte 2 @ 106
	.byte 2 @ 107
	.byte 2 @ 108
	.byte 2 @ 109
	.byte 2 @ 110
	.byte 2 @ 111
	.byte 2 @ 112
	.byte 2 @ 113
	.byte 2 @ 114
	.byte 2 @ 115
	.byte 2 @ 116
	.byte 2 @ 117
	.byte 2 @ 118
	.byte 2 @ 119
	.byte 2 @ 120
	.byte 2 @ 121
	.byte 2 @ 122
	.byte 2 @ 123
	.byte 2 @ 124
	.byte 2 @ 125
	.byte 2 @ 126
	.byte 2 @ 127

.set KeySplitTable11, . - 0    @ | 47 | 59 | 71 | 83 | 95
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 2 @ 60
	.byte 2 @ 61
	.byte 2 @ 62
	.byte 2 @ 63
	.byte 2 @ 64
	.byte 2 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 2 @ 70
	.byte 2 @ 71
	.byte 3 @ 72
	.byte 3 @ 73
	.byte 3 @ 74
	.byte 3 @ 75
	.byte 3 @ 76
	.byte 3 @ 77
	.byte 3 @ 78
	.byte 3 @ 79
	.byte 3 @ 80
	.byte 3 @ 81
	.byte 3 @ 82
	.byte 3 @ 83
	.byte 4 @ 84
	.byte 4 @ 85
	.byte 4 @ 86
	.byte 4 @ 87
	.byte 4 @ 88
	.byte 4 @ 89
	.byte 4 @ 90
	.byte 4 @ 91
	.byte 4 @ 92
	.byte 4 @ 93
	.byte 4 @ 94
	.byte 4 @ 95
	.byte 5 @ 96
	.byte 5 @ 97
	.byte 5 @ 98
	.byte 5 @ 99
	.byte 5 @ 100
	.byte 5 @ 101
	.byte 5 @ 102
	.byte 5 @ 103
	.byte 5 @ 104
	.byte 5 @ 105
	.byte 5 @ 106
	.byte 5 @ 107
	.byte 5 @ 108
	.byte 5 @ 109
	.byte 5 @ 110
	.byte 5 @ 111
	.byte 5 @ 112
	.byte 5 @ 113
	.byte 5 @ 114
	.byte 5 @ 115
	.byte 5 @ 116
	.byte 5 @ 117
	.byte 5 @ 118
	.byte 5 @ 119
	.byte 5 @ 120
	.byte 5 @ 121
	.byte 5 @ 122
	.byte 5 @ 123
	.byte 5 @ 124
	.byte 5 @ 125
	.byte 5 @ 126
	.byte 5 @ 127

.set KeySplitTable12, . - 0    @ | 71 | 83
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 0 @ 56
	.byte 0 @ 57
	.byte 0 @ 58
	.byte 0 @ 59
	.byte 0 @ 60
	.byte 0 @ 61
	.byte 0 @ 62
	.byte 0 @ 63
	.byte 0 @ 64
	.byte 0 @ 65
	.byte 0 @ 66
	.byte 0 @ 67
	.byte 0 @ 68
	.byte 0 @ 69
	.byte 0 @ 70
	.byte 0 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 1 @ 79
	.byte 1 @ 80
	.byte 1 @ 81
	.byte 1 @ 82
	.byte 1 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 2 @ 96
	.byte 2 @ 97
	.byte 2 @ 98
	.byte 2 @ 99
	.byte 2 @ 100
	.byte 2 @ 101
	.byte 2 @ 102
	.byte 2 @ 103
	.byte 2 @ 104
	.byte 2 @ 105
	.byte 2 @ 106
	.byte 2 @ 107
	.byte 2 @ 108
	.byte 2 @ 109
	.byte 2 @ 110
	.byte 2 @ 111
	.byte 2 @ 112
	.byte 2 @ 113
	.byte 2 @ 114
	.byte 2 @ 115
	.byte 2 @ 116
	.byte 2 @ 117
	.byte 2 @ 118
	.byte 2 @ 119
	.byte 2 @ 120
	.byte 2 @ 121
	.byte 2 @ 122
	.byte 2 @ 123
	.byte 2 @ 124
	.byte 2 @ 125
	.byte 2 @ 126
	.byte 2 @ 127

.set KeySplitTable13, . - 0    @ | 48 | 65 | 76 | 88
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 1 @ 63
	.byte 1 @ 64
	.byte 1 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 2 @ 70
	.byte 2 @ 71
	.byte 2 @ 72
	.byte 2 @ 73
	.byte 2 @ 74
	.byte 2 @ 75
	.byte 2 @ 76
	.byte 3 @ 77
	.byte 3 @ 78
	.byte 3 @ 79
	.byte 3 @ 80
	.byte 3 @ 81
	.byte 3 @ 82
	.byte 3 @ 83
	.byte 3 @ 84
	.byte 3 @ 85
	.byte 3 @ 86
	.byte 3 @ 87
	.byte 3 @ 88
	.byte 4 @ 89
	.byte 4 @ 90
	.byte 4 @ 91
	.byte 4 @ 92
	.byte 4 @ 93
	.byte 4 @ 94
	.byte 4 @ 95
	.byte 4 @ 96
	.byte 4 @ 97
	.byte 4 @ 98
	.byte 4 @ 99
	.byte 4 @ 100
	.byte 4 @ 101
	.byte 4 @ 102
	.byte 4 @ 103
	.byte 4 @ 104
	.byte 4 @ 105
	.byte 4 @ 106
	.byte 4 @ 107
	.byte 4 @ 108
	.byte 4 @ 109
	.byte 4 @ 110
	.byte 4 @ 111
	.byte 4 @ 112
	.byte 4 @ 113
	.byte 4 @ 114
	.byte 4 @ 115
	.byte 4 @ 116
	.byte 4 @ 117
	.byte 4 @ 118
	.byte 4 @ 119
	.byte 4 @ 120
	.byte 4 @ 121
	.byte 4 @ 122
	.byte 4 @ 123
	.byte 4 @ 124
	.byte 4 @ 125
	.byte 4 @ 126
	.byte 4 @ 127

.set KeySplitTable14, . - 0    @ | 66 | 78 | 90
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 0 @ 56
	.byte 0 @ 57
	.byte 0 @ 58
	.byte 0 @ 59
	.byte 0 @ 60
	.byte 0 @ 61
	.byte 0 @ 62
	.byte 0 @ 63
	.byte 0 @ 64
	.byte 0 @ 65
	.byte 0 @ 66
	.byte 1 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 2 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 3 @ 91
	.byte 3 @ 92
	.byte 3 @ 93
	.byte 3 @ 94
	.byte 3 @ 95
	.byte 3 @ 96
	.byte 3 @ 97
	.byte 3 @ 98
	.byte 3 @ 99
	.byte 3 @ 100
	.byte 3 @ 101
	.byte 3 @ 102
	.byte 3 @ 103
	.byte 3 @ 104
	.byte 3 @ 105
	.byte 3 @ 106
	.byte 3 @ 107
	.byte 3 @ 108
	.byte 3 @ 109
	.byte 3 @ 110
	.byte 3 @ 111
	.byte 3 @ 112
	.byte 3 @ 113
	.byte 3 @ 114
	.byte 3 @ 115
	.byte 3 @ 116
	.byte 3 @ 117
	.byte 3 @ 118
	.byte 3 @ 119
	.byte 3 @ 120
	.byte 3 @ 121
	.byte 3 @ 122
	.byte 3 @ 123
	.byte 3 @ 124
	.byte 3 @ 125
	.byte 3 @ 126
	.byte 3 @ 127

.set KeySplitTable15, . - 0    @ | 36 | 52 | 67
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 1 @ 37
	.byte 1 @ 38
	.byte 1 @ 39
	.byte 1 @ 40
	.byte 1 @ 41
	.byte 1 @ 42
	.byte 1 @ 43
	.byte 1 @ 44
	.byte 1 @ 45
	.byte 1 @ 46
	.byte 1 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 2 @ 53
	.byte 2 @ 54
	.byte 2 @ 55
	.byte 2 @ 56
	.byte 2 @ 57
	.byte 2 @ 58
	.byte 2 @ 59
	.byte 2 @ 60
	.byte 2 @ 61
	.byte 2 @ 62
	.byte 2 @ 63
	.byte 2 @ 64
	.byte 2 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 3 @ 68
	.byte 3 @ 69
	.byte 3 @ 70
	.byte 3 @ 71
	.byte 3 @ 72
	.byte 3 @ 73
	.byte 3 @ 74
	.byte 3 @ 75
	.byte 3 @ 76
	.byte 3 @ 77
	.byte 3 @ 78
	.byte 3 @ 79
	.byte 3 @ 80
	.byte 3 @ 81
	.byte 3 @ 82
	.byte 3 @ 83
	.byte 3 @ 84
	.byte 3 @ 85
	.byte 3 @ 86
	.byte 3 @ 87
	.byte 3 @ 88
	.byte 3 @ 89
	.byte 3 @ 90
	.byte 3 @ 91
	.byte 3 @ 92
	.byte 3 @ 93
	.byte 3 @ 94
	.byte 3 @ 95
	.byte 3 @ 96
	.byte 3 @ 97
	.byte 3 @ 98
	.byte 3 @ 99
	.byte 3 @ 100
	.byte 3 @ 101
	.byte 3 @ 102
	.byte 3 @ 103
	.byte 3 @ 104
	.byte 3 @ 105
	.byte 3 @ 106
	.byte 3 @ 107
	.byte 3 @ 108
	.byte 3 @ 109
	.byte 3 @ 110
	.byte 3 @ 111
	.byte 3 @ 112
	.byte 3 @ 113
	.byte 3 @ 114
	.byte 3 @ 115
	.byte 3 @ 116
	.byte 3 @ 117
	.byte 3 @ 118
	.byte 3 @ 119
	.byte 3 @ 120
	.byte 3 @ 121
	.byte 3 @ 122
	.byte 3 @ 123
	.byte 3 @ 124
	.byte 3 @ 125
	.byte 3 @ 126
	.byte 3 @ 127

.set KeySplitTable16, . - 0    @ | 59 | 77 | 89
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 0 @ 56
	.byte 0 @ 57
	.byte 0 @ 58
	.byte 0 @ 59
	.byte 1 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 1 @ 63
	.byte 1 @ 64
	.byte 1 @ 65
	.byte 1 @ 66
	.byte 1 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 2 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 2 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 3 @ 90
	.byte 3 @ 91
	.byte 3 @ 92
	.byte 3 @ 93
	.byte 3 @ 94
	.byte 3 @ 95
	.byte 3 @ 96
	.byte 3 @ 97
	.byte 3 @ 98
	.byte 3 @ 99
	.byte 3 @ 100
	.byte 3 @ 101
	.byte 3 @ 102
	.byte 3 @ 103
	.byte 3 @ 104
	.byte 3 @ 105
	.byte 3 @ 106
	.byte 3 @ 107
	.byte 3 @ 108
	.byte 3 @ 109
	.byte 3 @ 110
	.byte 3 @ 111
	.byte 3 @ 112
	.byte 3 @ 113
	.byte 3 @ 114
	.byte 3 @ 115
	.byte 3 @ 116
	.byte 3 @ 117
	.byte 3 @ 118
	.byte 3 @ 119
	.byte 3 @ 120
	.byte 3 @ 121
	.byte 3 @ 122
	.byte 3 @ 123
	.byte 3 @ 124
	.byte 3 @ 125
	.byte 3 @ 126
	.byte 3 @ 127

.set KeySplitTable17, . - 0    @ | 59
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 0 @ 56
	.byte 0 @ 57
	.byte 0 @ 58
	.byte 0 @ 59
	.byte 1 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 1 @ 63
	.byte 1 @ 64
	.byte 1 @ 65
	.byte 1 @ 66
	.byte 1 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 1 @ 79
	.byte 1 @ 80
	.byte 1 @ 81
	.byte 1 @ 82
	.byte 1 @ 83
	.byte 1 @ 84
	.byte 1 @ 85
	.byte 1 @ 86
	.byte 1 @ 87
	.byte 1 @ 88
	.byte 1 @ 89
	.byte 1 @ 90
	.byte 1 @ 91
	.byte 1 @ 92
	.byte 1 @ 93
	.byte 1 @ 94
	.byte 1 @ 95
	.byte 1 @ 96
	.byte 1 @ 97
	.byte 1 @ 98
	.byte 1 @ 99
	.byte 1 @ 100
	.byte 1 @ 101
	.byte 1 @ 102
	.byte 1 @ 103
	.byte 1 @ 104
	.byte 1 @ 105
	.byte 1 @ 106
	.byte 1 @ 107
	.byte 1 @ 108
	.byte 1 @ 109
	.byte 1 @ 110
	.byte 1 @ 111
	.byte 1 @ 112
	.byte 1 @ 113
	.byte 1 @ 114
	.byte 1 @ 115
	.byte 1 @ 116
	.byte 1 @ 117
	.byte 1 @ 118
	.byte 1 @ 119
	.byte 1 @ 120
	.byte 1 @ 121
	.byte 1 @ 122
	.byte 1 @ 123
	.byte 1 @ 124
	.byte 1 @ 125
	.byte 1 @ 126
	.byte 1 @ 127

.set KeySplitTable18, . - 0    @ | 35 | 47 | 59
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 1 @ 36
	.byte 1 @ 37
	.byte 1 @ 38
	.byte 1 @ 39
	.byte 1 @ 40
	.byte 1 @ 41
	.byte 1 @ 42
	.byte 1 @ 43
	.byte 1 @ 44
	.byte 1 @ 45
	.byte 1 @ 46
	.byte 1 @ 47
	.byte 2 @ 48
	.byte 2 @ 49
	.byte 2 @ 50
	.byte 2 @ 51
	.byte 2 @ 52
	.byte 2 @ 53
	.byte 2 @ 54
	.byte 2 @ 55
	.byte 2 @ 56
	.byte 2 @ 57
	.byte 2 @ 58
	.byte 2 @ 59
	.byte 3 @ 60
	.byte 3 @ 61
	.byte 3 @ 62
	.byte 3 @ 63
	.byte 3 @ 64
	.byte 3 @ 65
	.byte 3 @ 66
	.byte 3 @ 67
	.byte 3 @ 68
	.byte 3 @ 69
	.byte 3 @ 70
	.byte 3 @ 71
	.byte 3 @ 72
	.byte 3 @ 73
	.byte 3 @ 74
	.byte 3 @ 75
	.byte 3 @ 76
	.byte 3 @ 77
	.byte 3 @ 78
	.byte 3 @ 79
	.byte 3 @ 80
	.byte 3 @ 81
	.byte 3 @ 82
	.byte 3 @ 83
	.byte 3 @ 84
	.byte 3 @ 85
	.byte 3 @ 86
	.byte 3 @ 87
	.byte 3 @ 88
	.byte 3 @ 89
	.byte 3 @ 90
	.byte 3 @ 91
	.byte 3 @ 92
	.byte 3 @ 93
	.byte 3 @ 94
	.byte 3 @ 95
	.byte 3 @ 96
	.byte 3 @ 97
	.byte 3 @ 98
	.byte 3 @ 99
	.byte 3 @ 100
	.byte 3 @ 101
	.byte 3 @ 102
	.byte 3 @ 103
	.byte 3 @ 104
	.byte 3 @ 105
	.byte 3 @ 106
	.byte 3 @ 107
	.byte 3 @ 108
	.byte 3 @ 109
	.byte 3 @ 110
	.byte 3 @ 111
	.byte 3 @ 112
	.byte 3 @ 113
	.byte 3 @ 114
	.byte 3 @ 115
	.byte 3 @ 116
	.byte 3 @ 117
	.byte 3 @ 118
	.byte 3 @ 119
	.byte 3 @ 120
	.byte 3 @ 121
	.byte 3 @ 122
	.byte 3 @ 123
	.byte 3 @ 124
	.byte 3 @ 125
	.byte 3 @ 126
	.byte 3 @ 127

.set KeySplitTable19, . - 0    @ | 45 | 57 | 69
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 1 @ 46
	.byte 1 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 2 @ 58
	.byte 2 @ 59
	.byte 2 @ 60
	.byte 2 @ 61
	.byte 2 @ 62
	.byte 2 @ 63
	.byte 2 @ 64
	.byte 2 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 3 @ 70
	.byte 3 @ 71
	.byte 3 @ 72
	.byte 3 @ 73
	.byte 3 @ 74
	.byte 3 @ 75
	.byte 3 @ 76
	.byte 3 @ 77
	.byte 3 @ 78
	.byte 3 @ 79
	.byte 3 @ 80
	.byte 3 @ 81
	.byte 3 @ 82
	.byte 3 @ 83
	.byte 3 @ 84
	.byte 3 @ 85
	.byte 3 @ 86
	.byte 3 @ 87
	.byte 3 @ 88
	.byte 3 @ 89
	.byte 3 @ 90
	.byte 3 @ 91
	.byte 3 @ 92
	.byte 3 @ 93
	.byte 3 @ 94
	.byte 3 @ 95
	.byte 3 @ 96
	.byte 3 @ 97
	.byte 3 @ 98
	.byte 3 @ 99
	.byte 3 @ 100
	.byte 3 @ 101
	.byte 3 @ 102
	.byte 3 @ 103
	.byte 3 @ 104
	.byte 3 @ 105
	.byte 3 @ 106
	.byte 3 @ 107
	.byte 3 @ 108
	.byte 3 @ 109
	.byte 3 @ 110
	.byte 3 @ 111
	.byte 3 @ 112
	.byte 3 @ 113
	.byte 3 @ 114
	.byte 3 @ 115
	.byte 3 @ 116
	.byte 3 @ 117
	.byte 3 @ 118
	.byte 3 @ 119
	.byte 3 @ 120
	.byte 3 @ 121
	.byte 3 @ 122
	.byte 3 @ 123
	.byte 3 @ 124
	.byte 3 @ 125
	.byte 3 @ 126
	.byte 3 @ 127

.set KeySplitTable20, . - 0    @ | 47 | 59
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 2 @ 60
	.byte 2 @ 61
	.byte 2 @ 62
	.byte 2 @ 63
	.byte 2 @ 64
	.byte 2 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 2 @ 70
	.byte 2 @ 71
	.byte 2 @ 72
	.byte 2 @ 73
	.byte 2 @ 74
	.byte 2 @ 75
	.byte 2 @ 76
	.byte 2 @ 77
	.byte 2 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 2 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 2 @ 96
	.byte 2 @ 97
	.byte 2 @ 98
	.byte 2 @ 99
	.byte 2 @ 100
	.byte 2 @ 101
	.byte 2 @ 102
	.byte 2 @ 103
	.byte 2 @ 104
	.byte 2 @ 105
	.byte 2 @ 106
	.byte 2 @ 107
	.byte 2 @ 108
	.byte 2 @ 109
	.byte 2 @ 110
	.byte 2 @ 111
	.byte 2 @ 112
	.byte 2 @ 113
	.byte 2 @ 114
	.byte 2 @ 115
	.byte 2 @ 116
	.byte 2 @ 117
	.byte 2 @ 118
	.byte 2 @ 119
	.byte 2 @ 120
	.byte 2 @ 121
	.byte 2 @ 122
	.byte 2 @ 123
	.byte 2 @ 124
	.byte 2 @ 125
	.byte 2 @ 126
	.byte 2 @ 127

.set KeySplitTable21, . - 0    @ | 47 | 60 | 72 | 79
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 2 @ 61
	.byte 2 @ 62
	.byte 2 @ 63
	.byte 2 @ 64
	.byte 2 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 2 @ 70
	.byte 2 @ 71
	.byte 2 @ 72
	.byte 3 @ 73
	.byte 3 @ 74
	.byte 3 @ 75
	.byte 3 @ 76
	.byte 3 @ 77
	.byte 3 @ 78
	.byte 3 @ 79
	.byte 4 @ 80
	.byte 4 @ 81
	.byte 4 @ 82
	.byte 4 @ 83
	.byte 4 @ 84
	.byte 4 @ 85
	.byte 4 @ 86
	.byte 4 @ 87
	.byte 4 @ 88
	.byte 4 @ 89
	.byte 4 @ 90
	.byte 4 @ 91
	.byte 4 @ 92
	.byte 4 @ 93
	.byte 4 @ 94
	.byte 4 @ 95
	.byte 4 @ 96
	.byte 4 @ 97
	.byte 4 @ 98
	.byte 4 @ 99
	.byte 4 @ 100
	.byte 4 @ 101
	.byte 4 @ 102
	.byte 4 @ 103
	.byte 4 @ 104
	.byte 4 @ 105
	.byte 4 @ 106
	.byte 4 @ 107
	.byte 4 @ 108
	.byte 4 @ 109
	.byte 4 @ 110
	.byte 4 @ 111
	.byte 4 @ 112
	.byte 4 @ 113
	.byte 4 @ 114
	.byte 4 @ 115
	.byte 4 @ 116
	.byte 4 @ 117
	.byte 4 @ 118
	.byte 4 @ 119
	.byte 4 @ 120
	.byte 4 @ 121
	.byte 4 @ 122
	.byte 4 @ 123
	.byte 4 @ 124
	.byte 4 @ 125
	.byte 4 @ 126
	.byte 4 @ 127

.set KeySplitTable22, . - 0    @ | 43 | 50
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 1 @ 44
	.byte 1 @ 45
	.byte 1 @ 46
	.byte 1 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 2 @ 51
	.byte 2 @ 52
	.byte 2 @ 53
	.byte 2 @ 54
	.byte 2 @ 55
	.byte 2 @ 56
	.byte 2 @ 57
	.byte 2 @ 58
	.byte 2 @ 59
	.byte 2 @ 60
	.byte 2 @ 61
	.byte 2 @ 62
	.byte 2 @ 63
	.byte 2 @ 64
	.byte 2 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 2 @ 70
	.byte 2 @ 71
	.byte 2 @ 72
	.byte 2 @ 73
	.byte 2 @ 74
	.byte 2 @ 75
	.byte 2 @ 76
	.byte 2 @ 77
	.byte 2 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 2 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 2 @ 96
	.byte 2 @ 97
	.byte 2 @ 98
	.byte 2 @ 99
	.byte 2 @ 100
	.byte 2 @ 101
	.byte 2 @ 102
	.byte 2 @ 103
	.byte 2 @ 104
	.byte 2 @ 105
	.byte 2 @ 106
	.byte 2 @ 107
	.byte 2 @ 108
	.byte 2 @ 109
	.byte 2 @ 110
	.byte 2 @ 111
	.byte 2 @ 112
	.byte 2 @ 113
	.byte 2 @ 114
	.byte 2 @ 115
	.byte 2 @ 116
	.byte 2 @ 117
	.byte 2 @ 118
	.byte 2 @ 119
	.byte 2 @ 120
	.byte 2 @ 121
	.byte 2 @ 122
	.byte 2 @ 123
	.byte 2 @ 124
	.byte 2 @ 125
	.byte 2 @ 126
	.byte 2 @ 127

.set KeySplitTable23, . - 0    @ | 34 | 47
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 1 @ 35
	.byte 1 @ 36
	.byte 1 @ 37
	.byte 1 @ 38
	.byte 1 @ 39
	.byte 1 @ 40
	.byte 1 @ 41
	.byte 1 @ 42
	.byte 1 @ 43
	.byte 1 @ 44
	.byte 1 @ 45
	.byte 1 @ 46
	.byte 1 @ 47
	.byte 2 @ 48
	.byte 2 @ 49
	.byte 2 @ 50
	.byte 2 @ 51
	.byte 2 @ 52
	.byte 2 @ 53
	.byte 2 @ 54
	.byte 2 @ 55
	.byte 2 @ 56
	.byte 2 @ 57
	.byte 2 @ 58
	.byte 2 @ 59
	.byte 2 @ 60
	.byte 2 @ 61
	.byte 2 @ 62
	.byte 2 @ 63
	.byte 2 @ 64
	.byte 2 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 2 @ 70
	.byte 2 @ 71
	.byte 2 @ 72
	.byte 2 @ 73
	.byte 2 @ 74
	.byte 2 @ 75
	.byte 2 @ 76
	.byte 2 @ 77
	.byte 2 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 2 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 2 @ 96
	.byte 2 @ 97
	.byte 2 @ 98
	.byte 2 @ 99
	.byte 2 @ 100
	.byte 2 @ 101
	.byte 2 @ 102
	.byte 2 @ 103
	.byte 2 @ 104
	.byte 2 @ 105
	.byte 2 @ 106
	.byte 2 @ 107
	.byte 2 @ 108
	.byte 2 @ 109
	.byte 2 @ 110
	.byte 2 @ 111
	.byte 2 @ 112
	.byte 2 @ 113
	.byte 2 @ 114
	.byte 2 @ 115
	.byte 2 @ 116
	.byte 2 @ 117
	.byte 2 @ 118
	.byte 2 @ 119
	.byte 2 @ 120
	.byte 2 @ 121
	.byte 2 @ 122
	.byte 2 @ 123
	.byte 2 @ 124
	.byte 2 @ 125
	.byte 2 @ 126
	.byte 2 @ 127

.set KeySplitTable24, . - 0    @ | 47 | 69 | 88
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 1 @ 63
	.byte 1 @ 64
	.byte 1 @ 65
	.byte 1 @ 66
	.byte 1 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 2 @ 70
	.byte 2 @ 71
	.byte 2 @ 72
	.byte 2 @ 73
	.byte 2 @ 74
	.byte 2 @ 75
	.byte 2 @ 76
	.byte 2 @ 77
	.byte 2 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 2 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 3 @ 89
	.byte 3 @ 90
	.byte 3 @ 91
	.byte 3 @ 92
	.byte 3 @ 93
	.byte 3 @ 94
	.byte 3 @ 95
	.byte 3 @ 96
	.byte 3 @ 97
	.byte 3 @ 98
	.byte 3 @ 99
	.byte 3 @ 100
	.byte 3 @ 101
	.byte 3 @ 102
	.byte 3 @ 103
	.byte 3 @ 104
	.byte 3 @ 105
	.byte 3 @ 106
	.byte 3 @ 107
	.byte 3 @ 108
	.byte 3 @ 109
	.byte 3 @ 110
	.byte 3 @ 111
	.byte 3 @ 112
	.byte 3 @ 113
	.byte 3 @ 114
	.byte 3 @ 115
	.byte 3 @ 116
	.byte 3 @ 117
	.byte 3 @ 118
	.byte 3 @ 119
	.byte 3 @ 120
	.byte 3 @ 121
	.byte 3 @ 122
	.byte 3 @ 123
	.byte 3 @ 124
	.byte 3 @ 125
	.byte 3 @ 126
	.byte 3 @ 127

.set KeySplitTable25, . - 0    @ | 71
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 0 @ 56
	.byte 0 @ 57
	.byte 0 @ 58
	.byte 0 @ 59
	.byte 0 @ 60
	.byte 0 @ 61
	.byte 0 @ 62
	.byte 0 @ 63
	.byte 0 @ 64
	.byte 0 @ 65
	.byte 0 @ 66
	.byte 0 @ 67
	.byte 0 @ 68
	.byte 0 @ 69
	.byte 0 @ 70
	.byte 0 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 1 @ 79
	.byte 1 @ 80
	.byte 1 @ 81
	.byte 1 @ 82
	.byte 1 @ 83
	.byte 1 @ 84
	.byte 1 @ 85
	.byte 1 @ 86
	.byte 1 @ 87
	.byte 1 @ 88
	.byte 1 @ 89
	.byte 1 @ 90
	.byte 1 @ 91
	.byte 1 @ 92
	.byte 1 @ 93
	.byte 1 @ 94
	.byte 1 @ 95
	.byte 1 @ 96
	.byte 1 @ 97
	.byte 1 @ 98
	.byte 1 @ 99
	.byte 1 @ 100
	.byte 1 @ 101
	.byte 1 @ 102
	.byte 1 @ 103
	.byte 1 @ 104
	.byte 1 @ 105
	.byte 1 @ 106
	.byte 1 @ 107
	.byte 1 @ 108
	.byte 1 @ 109
	.byte 1 @ 110
	.byte 1 @ 111
	.byte 1 @ 112
	.byte 1 @ 113
	.byte 1 @ 114
	.byte 1 @ 115
	.byte 1 @ 116
	.byte 1 @ 117
	.byte 1 @ 118
	.byte 1 @ 119
	.byte 1 @ 120
	.byte 1 @ 121
	.byte 1 @ 122
	.byte 1 @ 123
	.byte 1 @ 124
	.byte 1 @ 125
	.byte 1 @ 126
	.byte 1 @ 127

.set KeySplitTable26, . - 0    @ | 71 | 83 | 95
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 0 @ 56
	.byte 0 @ 57
	.byte 0 @ 58
	.byte 0 @ 59
	.byte 0 @ 60
	.byte 0 @ 61
	.byte 0 @ 62
	.byte 0 @ 63
	.byte 0 @ 64
	.byte 0 @ 65
	.byte 0 @ 66
	.byte 0 @ 67
	.byte 0 @ 68
	.byte 0 @ 69
	.byte 0 @ 70
	.byte 0 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 1 @ 79
	.byte 1 @ 80
	.byte 1 @ 81
	.byte 1 @ 82
	.byte 1 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 3 @ 96
	.byte 3 @ 97
	.byte 3 @ 98
	.byte 3 @ 99
	.byte 3 @ 100
	.byte 3 @ 101
	.byte 3 @ 102
	.byte 3 @ 103
	.byte 3 @ 104
	.byte 3 @ 105
	.byte 3 @ 106
	.byte 3 @ 107
	.byte 3 @ 108
	.byte 3 @ 109
	.byte 3 @ 110
	.byte 3 @ 111
	.byte 3 @ 112
	.byte 3 @ 113
	.byte 3 @ 114
	.byte 3 @ 115
	.byte 3 @ 116
	.byte 3 @ 117
	.byte 3 @ 118
	.byte 3 @ 119
	.byte 3 @ 120
	.byte 3 @ 121
	.byte 3 @ 122
	.byte 3 @ 123
	.byte 3 @ 124
	.byte 3 @ 125
	.byte 3 @ 126
	.byte 3 @ 127

.set KeySplitTable27, . - 0    @ | 48
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 1 @ 63
	.byte 1 @ 64
	.byte 1 @ 65
	.byte 1 @ 66
	.byte 1 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 1 @ 79
	.byte 1 @ 80
	.byte 1 @ 81
	.byte 1 @ 82
	.byte 1 @ 83
	.byte 1 @ 84
	.byte 1 @ 85
	.byte 1 @ 86
	.byte 1 @ 87
	.byte 1 @ 88
	.byte 1 @ 89
	.byte 1 @ 90
	.byte 1 @ 91
	.byte 1 @ 92
	.byte 1 @ 93
	.byte 1 @ 94
	.byte 1 @ 95
	.byte 1 @ 96
	.byte 1 @ 97
	.byte 1 @ 98
	.byte 1 @ 99
	.byte 1 @ 100
	.byte 1 @ 101
	.byte 1 @ 102
	.byte 1 @ 103
	.byte 1 @ 104
	.byte 1 @ 105
	.byte 1 @ 106
	.byte 1 @ 107
	.byte 1 @ 108
	.byte 1 @ 109
	.byte 1 @ 110
	.byte 1 @ 111
	.byte 1 @ 112
	.byte 1 @ 113
	.byte 1 @ 114
	.byte 1 @ 115
	.byte 1 @ 116
	.byte 1 @ 117
	.byte 1 @ 118
	.byte 1 @ 119
	.byte 1 @ 120
	.byte 1 @ 121
	.byte 1 @ 122
	.byte 1 @ 123
	.byte 1 @ 124
	.byte 1 @ 125
	.byte 1 @ 126
	.byte 1 @ 127

.set KeySplitTable28, . - 0    @ | 43 | 53 | 69
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 1 @ 44
	.byte 1 @ 45
	.byte 1 @ 46
	.byte 1 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 2 @ 54
	.byte 2 @ 55
	.byte 2 @ 56
	.byte 2 @ 57
	.byte 2 @ 58
	.byte 2 @ 59
	.byte 2 @ 60
	.byte 2 @ 61
	.byte 2 @ 62
	.byte 2 @ 63
	.byte 2 @ 64
	.byte 2 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 3 @ 70
	.byte 3 @ 71
	.byte 3 @ 72
	.byte 3 @ 73
	.byte 3 @ 74
	.byte 3 @ 75
	.byte 3 @ 76
	.byte 3 @ 77
	.byte 3 @ 78
	.byte 3 @ 79
	.byte 3 @ 80
	.byte 3 @ 81
	.byte 3 @ 82
	.byte 3 @ 83
	.byte 3 @ 84
	.byte 3 @ 85
	.byte 3 @ 86
	.byte 3 @ 87
	.byte 3 @ 88
	.byte 3 @ 89
	.byte 3 @ 90
	.byte 3 @ 91
	.byte 3 @ 92
	.byte 3 @ 93
	.byte 3 @ 94
	.byte 3 @ 95
	.byte 3 @ 96
	.byte 3 @ 97
	.byte 3 @ 98
	.byte 3 @ 99
	.byte 3 @ 100
	.byte 3 @ 101
	.byte 3 @ 102
	.byte 3 @ 103
	.byte 3 @ 104
	.byte 3 @ 105
	.byte 3 @ 106
	.byte 3 @ 107
	.byte 3 @ 108
	.byte 3 @ 109
	.byte 3 @ 110
	.byte 3 @ 111
	.byte 3 @ 112
	.byte 3 @ 113
	.byte 3 @ 114
	.byte 3 @ 115
	.byte 3 @ 116
	.byte 3 @ 117
	.byte 3 @ 118
	.byte 3 @ 119
	.byte 3 @ 120
	.byte 3 @ 121
	.byte 3 @ 122
	.byte 3 @ 123
	.byte 3 @ 124
	.byte 3 @ 125
	.byte 3 @ 126
	.byte 3 @ 127

.set KeySplitTable29, . - 0    @ | 64 | 84
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 0 @ 56
	.byte 0 @ 57
	.byte 0 @ 58
	.byte 0 @ 59
	.byte 0 @ 60
	.byte 0 @ 61
	.byte 0 @ 62
	.byte 0 @ 63
	.byte 0 @ 64
	.byte 1 @ 65
	.byte 1 @ 66
	.byte 1 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 1 @ 79
	.byte 1 @ 80
	.byte 1 @ 81
	.byte 1 @ 82
	.byte 1 @ 83
	.byte 1 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 2 @ 96
	.byte 2 @ 97
	.byte 2 @ 98
	.byte 2 @ 99
	.byte 2 @ 100
	.byte 2 @ 101
	.byte 2 @ 102
	.byte 2 @ 103
	.byte 2 @ 104
	.byte 2 @ 105
	.byte 2 @ 106
	.byte 2 @ 107
	.byte 2 @ 108
	.byte 2 @ 109
	.byte 2 @ 110
	.byte 2 @ 111
	.byte 2 @ 112
	.byte 2 @ 113
	.byte 2 @ 114
	.byte 2 @ 115
	.byte 2 @ 116
	.byte 2 @ 117
	.byte 2 @ 118
	.byte 2 @ 119
	.byte 2 @ 120
	.byte 2 @ 121
	.byte 2 @ 122
	.byte 2 @ 123
	.byte 2 @ 124
	.byte 2 @ 125
	.byte 2 @ 126
	.byte 2 @ 127

.set KeySplitTable30, . - 0    @ | 52 | 62
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 2 @ 63
	.byte 2 @ 64
	.byte 2 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 2 @ 70
	.byte 2 @ 71
	.byte 2 @ 72
	.byte 2 @ 73
	.byte 2 @ 74
	.byte 2 @ 75
	.byte 2 @ 76
	.byte 2 @ 77
	.byte 2 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 2 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 2 @ 96
	.byte 2 @ 97
	.byte 2 @ 98
	.byte 2 @ 99
	.byte 2 @ 100
	.byte 2 @ 101
	.byte 2 @ 102
	.byte 2 @ 103
	.byte 2 @ 104
	.byte 2 @ 105
	.byte 2 @ 106
	.byte 2 @ 107
	.byte 2 @ 108
	.byte 2 @ 109
	.byte 2 @ 110
	.byte 2 @ 111
	.byte 2 @ 112
	.byte 2 @ 113
	.byte 2 @ 114
	.byte 2 @ 115
	.byte 2 @ 116
	.byte 2 @ 117
	.byte 2 @ 118
	.byte 2 @ 119
	.byte 2 @ 120
	.byte 2 @ 121
	.byte 2 @ 122
	.byte 2 @ 123
	.byte 2 @ 124
	.byte 2 @ 125
	.byte 2 @ 126
	.byte 2 @ 127

.set KeySplitTable31, . - 0    @ | 31
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 1 @ 32
	.byte 1 @ 33
	.byte 1 @ 34
	.byte 1 @ 35
	.byte 1 @ 36
	.byte 1 @ 37
	.byte 1 @ 38
	.byte 1 @ 39
	.byte 1 @ 40
	.byte 1 @ 41
	.byte 1 @ 42
	.byte 1 @ 43
	.byte 1 @ 44
	.byte 1 @ 45
	.byte 1 @ 46
	.byte 1 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 1 @ 63
	.byte 1 @ 64
	.byte 1 @ 65
	.byte 1 @ 66
	.byte 1 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 1 @ 79
	.byte 1 @ 80
	.byte 1 @ 81
	.byte 1 @ 82
	.byte 1 @ 83
	.byte 1 @ 84
	.byte 1 @ 85
	.byte 1 @ 86
	.byte 1 @ 87
	.byte 1 @ 88
	.byte 1 @ 89
	.byte 1 @ 90
	.byte 1 @ 91
	.byte 1 @ 92
	.byte 1 @ 93
	.byte 1 @ 94
	.byte 1 @ 95
	.byte 1 @ 96
	.byte 1 @ 97
	.byte 1 @ 98
	.byte 1 @ 99
	.byte 1 @ 100
	.byte 1 @ 101
	.byte 1 @ 102
	.byte 1 @ 103
	.byte 1 @ 104
	.byte 1 @ 105
	.byte 1 @ 106
	.byte 1 @ 107
	.byte 1 @ 108
	.byte 1 @ 109
	.byte 1 @ 110
	.byte 1 @ 111
	.byte 1 @ 112
	.byte 1 @ 113
	.byte 1 @ 114
	.byte 1 @ 115
	.byte 1 @ 116
	.byte 1 @ 117
	.byte 1 @ 118
	.byte 1 @ 119
	.byte 1 @ 120
	.byte 1 @ 121
	.byte 1 @ 122
	.byte 1 @ 123
	.byte 1 @ 124
	.byte 1 @ 125
	.byte 1 @ 126
	.byte 1 @ 127

.set KeySplitTable32, . - 0    @ | 47 | 60 | 72
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 2 @ 61
	.byte 2 @ 62
	.byte 2 @ 63
	.byte 2 @ 64
	.byte 2 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 2 @ 70
	.byte 2 @ 71
	.byte 2 @ 72
	.byte 3 @ 73
	.byte 3 @ 74
	.byte 3 @ 75
	.byte 3 @ 76
	.byte 3 @ 77
	.byte 3 @ 78
	.byte 3 @ 79
	.byte 3 @ 80
	.byte 3 @ 81
	.byte 3 @ 82
	.byte 3 @ 83
	.byte 3 @ 84
	.byte 3 @ 85
	.byte 3 @ 86
	.byte 3 @ 87
	.byte 3 @ 88
	.byte 3 @ 89
	.byte 3 @ 90
	.byte 3 @ 91
	.byte 3 @ 92
	.byte 3 @ 93
	.byte 3 @ 94
	.byte 3 @ 95
	.byte 3 @ 96
	.byte 3 @ 97
	.byte 3 @ 98
	.byte 3 @ 99
	.byte 3 @ 100
	.byte 3 @ 101
	.byte 3 @ 102
	.byte 3 @ 103
	.byte 3 @ 104
	.byte 3 @ 105
	.byte 3 @ 106
	.byte 3 @ 107
	.byte 3 @ 108
	.byte 3 @ 109
	.byte 3 @ 110
	.byte 3 @ 111
	.byte 3 @ 112
	.byte 3 @ 113
	.byte 3 @ 114
	.byte 3 @ 115
	.byte 3 @ 116
	.byte 3 @ 117
	.byte 3 @ 118
	.byte 3 @ 119
	.byte 3 @ 120
	.byte 3 @ 121
	.byte 3 @ 122
	.byte 3 @ 123
	.byte 3 @ 124
	.byte 3 @ 125
	.byte 3 @ 126
	.byte 3 @ 127

.set KeySplitTable33, . - 0    @ | 72 | 89
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 0 @ 56
	.byte 0 @ 57
	.byte 0 @ 58
	.byte 0 @ 59
	.byte 0 @ 60
	.byte 0 @ 61
	.byte 0 @ 62
	.byte 0 @ 63
	.byte 0 @ 64
	.byte 0 @ 65
	.byte 0 @ 66
	.byte 0 @ 67
	.byte 0 @ 68
	.byte 0 @ 69
	.byte 0 @ 70
	.byte 0 @ 71
	.byte 0 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 1 @ 79
	.byte 1 @ 80
	.byte 1 @ 81
	.byte 1 @ 82
	.byte 1 @ 83
	.byte 1 @ 84
	.byte 1 @ 85
	.byte 1 @ 86
	.byte 1 @ 87
	.byte 1 @ 88
	.byte 1 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 2 @ 96
	.byte 2 @ 97
	.byte 2 @ 98
	.byte 2 @ 99
	.byte 2 @ 100
	.byte 2 @ 101
	.byte 2 @ 102
	.byte 2 @ 103
	.byte 2 @ 104
	.byte 2 @ 105
	.byte 2 @ 106
	.byte 2 @ 107
	.byte 2 @ 108
	.byte 2 @ 109
	.byte 2 @ 110
	.byte 2 @ 111
	.byte 2 @ 112
	.byte 2 @ 113
	.byte 2 @ 114
	.byte 2 @ 115
	.byte 2 @ 116
	.byte 2 @ 117
	.byte 2 @ 118
	.byte 2 @ 119
	.byte 2 @ 120
	.byte 2 @ 121
	.byte 2 @ 122
	.byte 2 @ 123
	.byte 2 @ 124
	.byte 2 @ 125
	.byte 2 @ 126
	.byte 2 @ 127

.set KeySplitTable34, . - 0    @ | 57
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 0 @ 56
	.byte 0 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 1 @ 63
	.byte 1 @ 64
	.byte 1 @ 65
	.byte 1 @ 66
	.byte 1 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 1 @ 79
	.byte 1 @ 80
	.byte 1 @ 81
	.byte 1 @ 82
	.byte 1 @ 83
	.byte 1 @ 84
	.byte 1 @ 85
	.byte 1 @ 86
	.byte 1 @ 87
	.byte 1 @ 88
	.byte 1 @ 89
	.byte 1 @ 90
	.byte 1 @ 91
	.byte 1 @ 92
	.byte 1 @ 93
	.byte 1 @ 94
	.byte 1 @ 95
	.byte 1 @ 96
	.byte 1 @ 97
	.byte 1 @ 98
	.byte 1 @ 99
	.byte 1 @ 100
	.byte 1 @ 101
	.byte 1 @ 102
	.byte 1 @ 103
	.byte 1 @ 104
	.byte 1 @ 105
	.byte 1 @ 106
	.byte 1 @ 107
	.byte 1 @ 108
	.byte 1 @ 109
	.byte 1 @ 110
	.byte 1 @ 111
	.byte 1 @ 112
	.byte 1 @ 113
	.byte 1 @ 114
	.byte 1 @ 115
	.byte 1 @ 116
	.byte 1 @ 117
	.byte 1 @ 118
	.byte 1 @ 119
	.byte 1 @ 120
	.byte 1 @ 121
	.byte 1 @ 122
	.byte 1 @ 123
	.byte 1 @ 124
	.byte 1 @ 125
	.byte 1 @ 126
	.byte 1 @ 127

.set KeySplitTable35, . - 0    @ | 43 | 55 | 67 | 79
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 1 @ 44
	.byte 1 @ 45
	.byte 1 @ 46
	.byte 1 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 2 @ 56
	.byte 2 @ 57
	.byte 2 @ 58
	.byte 2 @ 59
	.byte 2 @ 60
	.byte 2 @ 61
	.byte 2 @ 62
	.byte 2 @ 63
	.byte 2 @ 64
	.byte 2 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 3 @ 68
	.byte 3 @ 69
	.byte 3 @ 70
	.byte 3 @ 71
	.byte 3 @ 72
	.byte 3 @ 73
	.byte 3 @ 74
	.byte 3 @ 75
	.byte 3 @ 76
	.byte 3 @ 77
	.byte 3 @ 78
	.byte 3 @ 79
	.byte 4 @ 80
	.byte 4 @ 81
	.byte 4 @ 82
	.byte 4 @ 83
	.byte 4 @ 84
	.byte 4 @ 85
	.byte 4 @ 86
	.byte 4 @ 87
	.byte 4 @ 88
	.byte 4 @ 89
	.byte 4 @ 90
	.byte 4 @ 91
	.byte 4 @ 92
	.byte 4 @ 93
	.byte 4 @ 94
	.byte 4 @ 95
	.byte 4 @ 96
	.byte 4 @ 97
	.byte 4 @ 98
	.byte 4 @ 99
	.byte 4 @ 100
	.byte 4 @ 101
	.byte 4 @ 102
	.byte 4 @ 103
	.byte 4 @ 104
	.byte 4 @ 105
	.byte 4 @ 106
	.byte 4 @ 107
	.byte 4 @ 108
	.byte 4 @ 109
	.byte 4 @ 110
	.byte 4 @ 111
	.byte 4 @ 112
	.byte 4 @ 113
	.byte 4 @ 114
	.byte 4 @ 115
	.byte 4 @ 116
	.byte 4 @ 117
	.byte 4 @ 118
	.byte 4 @ 119
	.byte 4 @ 120
	.byte 4 @ 121
	.byte 4 @ 122
	.byte 4 @ 123
	.byte 4 @ 124
	.byte 4 @ 125
	.byte 4 @ 126
	.byte 4 @ 127

.set KeySplitTable36, . - 0    @ | 67
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 0 @ 56
	.byte 0 @ 57
	.byte 0 @ 58
	.byte 0 @ 59
	.byte 0 @ 60
	.byte 0 @ 61
	.byte 0 @ 62
	.byte 0 @ 63
	.byte 0 @ 64
	.byte 0 @ 65
	.byte 0 @ 66
	.byte 0 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 1 @ 79
	.byte 1 @ 80
	.byte 1 @ 81
	.byte 1 @ 82
	.byte 1 @ 83
	.byte 1 @ 84
	.byte 1 @ 85
	.byte 1 @ 86
	.byte 1 @ 87
	.byte 1 @ 88
	.byte 1 @ 89
	.byte 1 @ 90
	.byte 1 @ 91
	.byte 1 @ 92
	.byte 1 @ 93
	.byte 1 @ 94
	.byte 1 @ 95
	.byte 1 @ 96
	.byte 1 @ 97
	.byte 1 @ 98
	.byte 1 @ 99
	.byte 1 @ 100
	.byte 1 @ 101
	.byte 1 @ 102
	.byte 1 @ 103
	.byte 1 @ 104
	.byte 1 @ 105
	.byte 1 @ 106
	.byte 1 @ 107
	.byte 1 @ 108
	.byte 1 @ 109
	.byte 1 @ 110
	.byte 1 @ 111
	.byte 1 @ 112
	.byte 1 @ 113
	.byte 1 @ 114
	.byte 1 @ 115
	.byte 1 @ 116
	.byte 1 @ 117
	.byte 1 @ 118
	.byte 1 @ 119
	.byte 1 @ 120
	.byte 1 @ 121
	.byte 1 @ 122
	.byte 1 @ 123
	.byte 1 @ 124
	.byte 1 @ 125
	.byte 1 @ 126
	.byte 1 @ 127

.set KeySplitTable37, . - 0    @ | 43 | 55 | 67
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 1 @ 44
	.byte 1 @ 45
	.byte 1 @ 46
	.byte 1 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 2 @ 56
	.byte 2 @ 57
	.byte 2 @ 58
	.byte 2 @ 59
	.byte 2 @ 60
	.byte 2 @ 61
	.byte 2 @ 62
	.byte 2 @ 63
	.byte 2 @ 64
	.byte 2 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 3 @ 68
	.byte 3 @ 69
	.byte 3 @ 70
	.byte 3 @ 71
	.byte 3 @ 72
	.byte 3 @ 73
	.byte 3 @ 74
	.byte 3 @ 75
	.byte 3 @ 76
	.byte 3 @ 77
	.byte 3 @ 78
	.byte 3 @ 79
	.byte 3 @ 80
	.byte 3 @ 81
	.byte 3 @ 82
	.byte 3 @ 83
	.byte 3 @ 84
	.byte 3 @ 85
	.byte 3 @ 86
	.byte 3 @ 87
	.byte 3 @ 88
	.byte 3 @ 89
	.byte 3 @ 90
	.byte 3 @ 91
	.byte 3 @ 92
	.byte 3 @ 93
	.byte 3 @ 94
	.byte 3 @ 95
	.byte 3 @ 96
	.byte 3 @ 97
	.byte 3 @ 98
	.byte 3 @ 99
	.byte 3 @ 100
	.byte 3 @ 101
	.byte 3 @ 102
	.byte 3 @ 103
	.byte 3 @ 104
	.byte 3 @ 105
	.byte 3 @ 106
	.byte 3 @ 107
	.byte 3 @ 108
	.byte 3 @ 109
	.byte 3 @ 110
	.byte 3 @ 111
	.byte 3 @ 112
	.byte 3 @ 113
	.byte 3 @ 114
	.byte 3 @ 115
	.byte 3 @ 116
	.byte 3 @ 117
	.byte 3 @ 118
	.byte 3 @ 119
	.byte 3 @ 120
	.byte 3 @ 121
	.byte 3 @ 122
	.byte 3 @ 123
	.byte 3 @ 124
	.byte 3 @ 125
	.byte 3 @ 126
	.byte 3 @ 127

.set KeySplitTable38, . - 0    @ | 67 | 79
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 0 @ 56
	.byte 0 @ 57
	.byte 0 @ 58
	.byte 0 @ 59
	.byte 0 @ 60
	.byte 0 @ 61
	.byte 0 @ 62
	.byte 0 @ 63
	.byte 0 @ 64
	.byte 0 @ 65
	.byte 0 @ 66
	.byte 0 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 1 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 2 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 2 @ 96
	.byte 2 @ 97
	.byte 2 @ 98
	.byte 2 @ 99
	.byte 2 @ 100
	.byte 2 @ 101
	.byte 2 @ 102
	.byte 2 @ 103
	.byte 2 @ 104
	.byte 2 @ 105
	.byte 2 @ 106
	.byte 2 @ 107
	.byte 2 @ 108
	.byte 2 @ 109
	.byte 2 @ 110
	.byte 2 @ 111
	.byte 2 @ 112
	.byte 2 @ 113
	.byte 2 @ 114
	.byte 2 @ 115
	.byte 2 @ 116
	.byte 2 @ 117
	.byte 2 @ 118
	.byte 2 @ 119
	.byte 2 @ 120
	.byte 2 @ 121
	.byte 2 @ 122
	.byte 2 @ 123
	.byte 2 @ 124
	.byte 2 @ 125
	.byte 2 @ 126
	.byte 2 @ 127

.set KeySplitTable39, . - 0    @ | 65 | 74
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 0 @ 56
	.byte 0 @ 57
	.byte 0 @ 58
	.byte 0 @ 59
	.byte 0 @ 60
	.byte 0 @ 61
	.byte 0 @ 62
	.byte 0 @ 63
	.byte 0 @ 64
	.byte 0 @ 65
	.byte 1 @ 66
	.byte 1 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 2 @ 75
	.byte 2 @ 76
	.byte 2 @ 77
	.byte 2 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 2 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 2 @ 96
	.byte 2 @ 97
	.byte 2 @ 98
	.byte 2 @ 99
	.byte 2 @ 100
	.byte 2 @ 101
	.byte 2 @ 102
	.byte 2 @ 103
	.byte 2 @ 104
	.byte 2 @ 105
	.byte 2 @ 106
	.byte 2 @ 107
	.byte 2 @ 108
	.byte 2 @ 109
	.byte 2 @ 110
	.byte 2 @ 111
	.byte 2 @ 112
	.byte 2 @ 113
	.byte 2 @ 114
	.byte 2 @ 115
	.byte 2 @ 116
	.byte 2 @ 117
	.byte 2 @ 118
	.byte 2 @ 119
	.byte 2 @ 120
	.byte 2 @ 121
	.byte 2 @ 122
	.byte 2 @ 123
	.byte 2 @ 124
	.byte 2 @ 125
	.byte 2 @ 126
	.byte 2 @ 127

.set KeySplitTable40, . - 0    @ | 55 | 67
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 1 @ 63
	.byte 1 @ 64
	.byte 1 @ 65
	.byte 1 @ 66
	.byte 1 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 2 @ 70
	.byte 2 @ 71
	.byte 2 @ 72
	.byte 2 @ 73
	.byte 2 @ 74
	.byte 2 @ 75
	.byte 2 @ 76
	.byte 2 @ 77
	.byte 2 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 2 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 2 @ 96
	.byte 2 @ 97
	.byte 2 @ 98
	.byte 2 @ 99
	.byte 2 @ 100
	.byte 2 @ 101
	.byte 2 @ 102
	.byte 2 @ 103
	.byte 2 @ 104
	.byte 2 @ 105
	.byte 2 @ 106
	.byte 2 @ 107
	.byte 2 @ 108
	.byte 2 @ 109
	.byte 2 @ 110
	.byte 2 @ 111
	.byte 2 @ 112
	.byte 2 @ 113
	.byte 2 @ 114
	.byte 2 @ 115
	.byte 2 @ 116
	.byte 2 @ 117
	.byte 2 @ 118
	.byte 2 @ 119
	.byte 2 @ 120
	.byte 2 @ 121
	.byte 2 @ 122
	.byte 2 @ 123
	.byte 2 @ 124
	.byte 2 @ 125
	.byte 2 @ 126
	.byte 2 @ 127

.set KeySplitTable41, . - 0    @ | 52 | 60 | 69
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 2 @ 61
	.byte 2 @ 62
	.byte 2 @ 63
	.byte 2 @ 64
	.byte 2 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 3 @ 70
	.byte 3 @ 71
	.byte 3 @ 72
	.byte 3 @ 73
	.byte 3 @ 74
	.byte 3 @ 75
	.byte 3 @ 76
	.byte 3 @ 77
	.byte 3 @ 78
	.byte 3 @ 79
	.byte 3 @ 80
	.byte 3 @ 81
	.byte 3 @ 82
	.byte 3 @ 83
	.byte 3 @ 84
	.byte 3 @ 85
	.byte 3 @ 86
	.byte 3 @ 87
	.byte 3 @ 88
	.byte 3 @ 89
	.byte 3 @ 90
	.byte 3 @ 91
	.byte 3 @ 92
	.byte 3 @ 93
	.byte 3 @ 94
	.byte 3 @ 95
	.byte 3 @ 96
	.byte 3 @ 97
	.byte 3 @ 98
	.byte 3 @ 99
	.byte 3 @ 100
	.byte 3 @ 101
	.byte 3 @ 102
	.byte 3 @ 103
	.byte 3 @ 104
	.byte 3 @ 105
	.byte 3 @ 106
	.byte 3 @ 107
	.byte 3 @ 108
	.byte 3 @ 109
	.byte 3 @ 110
	.byte 3 @ 111
	.byte 3 @ 112
	.byte 3 @ 113
	.byte 3 @ 114
	.byte 3 @ 115
	.byte 3 @ 116
	.byte 3 @ 117
	.byte 3 @ 118
	.byte 3 @ 119
	.byte 3 @ 120
	.byte 3 @ 121
	.byte 3 @ 122
	.byte 3 @ 123
	.byte 3 @ 124
	.byte 3 @ 125
	.byte 3 @ 126
	.byte 3 @ 127

.set KeySplitTable42, . - 0    @ | 45
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 1 @ 46
	.byte 1 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 1 @ 63
	.byte 1 @ 64
	.byte 1 @ 65
	.byte 1 @ 66
	.byte 1 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 1 @ 79
	.byte 1 @ 80
	.byte 1 @ 81
	.byte 1 @ 82
	.byte 1 @ 83
	.byte 1 @ 84
	.byte 1 @ 85
	.byte 1 @ 86
	.byte 1 @ 87
	.byte 1 @ 88
	.byte 1 @ 89
	.byte 1 @ 90
	.byte 1 @ 91
	.byte 1 @ 92
	.byte 1 @ 93
	.byte 1 @ 94
	.byte 1 @ 95
	.byte 1 @ 96
	.byte 1 @ 97
	.byte 1 @ 98
	.byte 1 @ 99
	.byte 1 @ 100
	.byte 1 @ 101
	.byte 1 @ 102
	.byte 1 @ 103
	.byte 1 @ 104
	.byte 1 @ 105
	.byte 1 @ 106
	.byte 1 @ 107
	.byte 1 @ 108
	.byte 1 @ 109
	.byte 1 @ 110
	.byte 1 @ 111
	.byte 1 @ 112
	.byte 1 @ 113
	.byte 1 @ 114
	.byte 1 @ 115
	.byte 1 @ 116
	.byte 1 @ 117
	.byte 1 @ 118
	.byte 1 @ 119
	.byte 1 @ 120
	.byte 1 @ 121
	.byte 1 @ 122
	.byte 1 @ 123
	.byte 1 @ 124
	.byte 1 @ 125
	.byte 1 @ 126
	.byte 1 @ 127

.set KeySplitTable43, . - 0    @ | 53
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 1 @ 63
	.byte 1 @ 64
	.byte 1 @ 65
	.byte 1 @ 66
	.byte 1 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 1 @ 79
	.byte 1 @ 80
	.byte 1 @ 81
	.byte 1 @ 82
	.byte 1 @ 83
	.byte 1 @ 84
	.byte 1 @ 85
	.byte 1 @ 86
	.byte 1 @ 87
	.byte 1 @ 88
	.byte 1 @ 89
	.byte 1 @ 90
	.byte 1 @ 91
	.byte 1 @ 92
	.byte 1 @ 93
	.byte 1 @ 94
	.byte 1 @ 95
	.byte 1 @ 96
	.byte 1 @ 97
	.byte 1 @ 98
	.byte 1 @ 99
	.byte 1 @ 100
	.byte 1 @ 101
	.byte 1 @ 102
	.byte 1 @ 103
	.byte 1 @ 104
	.byte 1 @ 105
	.byte 1 @ 106
	.byte 1 @ 107
	.byte 1 @ 108
	.byte 1 @ 109
	.byte 1 @ 110
	.byte 1 @ 111
	.byte 1 @ 112
	.byte 1 @ 113
	.byte 1 @ 114
	.byte 1 @ 115
	.byte 1 @ 116
	.byte 1 @ 117
	.byte 1 @ 118
	.byte 1 @ 119
	.byte 1 @ 120
	.byte 1 @ 121
	.byte 1 @ 122
	.byte 1 @ 123
	.byte 1 @ 124
	.byte 1 @ 125
	.byte 1 @ 126
	.byte 1 @ 127

.set KeySplitTable44, . - 0    @ | 43
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 1 @ 44
	.byte 1 @ 45
	.byte 1 @ 46
	.byte 1 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 1 @ 63
	.byte 1 @ 64
	.byte 1 @ 65
	.byte 1 @ 66
	.byte 1 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 1 @ 78
	.byte 1 @ 79
	.byte 1 @ 80
	.byte 1 @ 81
	.byte 1 @ 82
	.byte 1 @ 83
	.byte 1 @ 84
	.byte 1 @ 85
	.byte 1 @ 86
	.byte 1 @ 87
	.byte 1 @ 88
	.byte 1 @ 89
	.byte 1 @ 90
	.byte 1 @ 91
	.byte 1 @ 92
	.byte 1 @ 93
	.byte 1 @ 94
	.byte 1 @ 95
	.byte 1 @ 96
	.byte 1 @ 97
	.byte 1 @ 98
	.byte 1 @ 99
	.byte 1 @ 100
	.byte 1 @ 101
	.byte 1 @ 102
	.byte 1 @ 103
	.byte 1 @ 104
	.byte 1 @ 105
	.byte 1 @ 106
	.byte 1 @ 107
	.byte 1 @ 108
	.byte 1 @ 109
	.byte 1 @ 110
	.byte 1 @ 111
	.byte 1 @ 112
	.byte 1 @ 113
	.byte 1 @ 114
	.byte 1 @ 115
	.byte 1 @ 116
	.byte 1 @ 117
	.byte 1 @ 118
	.byte 1 @ 119
	.byte 1 @ 120
	.byte 1 @ 121
	.byte 1 @ 122
	.byte 1 @ 123
	.byte 1 @ 124
	.byte 1 @ 125
	.byte 1 @ 126
	.byte 1 @ 127

.set KeySplitTable45, . - 0    @ | 65 | 74 | 83
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 0 @ 56
	.byte 0 @ 57
	.byte 0 @ 58
	.byte 0 @ 59
	.byte 0 @ 60
	.byte 0 @ 61
	.byte 0 @ 62
	.byte 0 @ 63
	.byte 0 @ 64
	.byte 0 @ 65
	.byte 1 @ 66
	.byte 1 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 2 @ 75
	.byte 2 @ 76
	.byte 2 @ 77
	.byte 2 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 2 @ 83
	.byte 3 @ 84
	.byte 3 @ 85
	.byte 3 @ 86
	.byte 3 @ 87
	.byte 3 @ 88
	.byte 3 @ 89
	.byte 3 @ 90
	.byte 3 @ 91
	.byte 3 @ 92
	.byte 3 @ 93
	.byte 3 @ 94
	.byte 3 @ 95
	.byte 3 @ 96
	.byte 3 @ 97
	.byte 3 @ 98
	.byte 3 @ 99
	.byte 3 @ 100
	.byte 3 @ 101
	.byte 3 @ 102
	.byte 3 @ 103
	.byte 3 @ 104
	.byte 3 @ 105
	.byte 3 @ 106
	.byte 3 @ 107
	.byte 3 @ 108
	.byte 3 @ 109
	.byte 3 @ 110
	.byte 3 @ 111
	.byte 3 @ 112
	.byte 3 @ 113
	.byte 3 @ 114
	.byte 3 @ 115
	.byte 3 @ 116
	.byte 3 @ 117
	.byte 3 @ 118
	.byte 3 @ 119
	.byte 3 @ 120
	.byte 3 @ 121
	.byte 3 @ 122
	.byte 3 @ 123
	.byte 3 @ 124
	.byte 3 @ 125
	.byte 3 @ 126
	.byte 3 @ 127

.set KeySplitTable46, . - 0    @ | 69 | 77
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 0 @ 56
	.byte 0 @ 57
	.byte 0 @ 58
	.byte 0 @ 59
	.byte 0 @ 60
	.byte 0 @ 61
	.byte 0 @ 62
	.byte 0 @ 63
	.byte 0 @ 64
	.byte 0 @ 65
	.byte 0 @ 66
	.byte 0 @ 67
	.byte 0 @ 68
	.byte 0 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 1 @ 77
	.byte 2 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 2 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 2 @ 96
	.byte 2 @ 97
	.byte 2 @ 98
	.byte 2 @ 99
	.byte 2 @ 100
	.byte 2 @ 101
	.byte 2 @ 102
	.byte 2 @ 103
	.byte 2 @ 104
	.byte 2 @ 105
	.byte 2 @ 106
	.byte 2 @ 107
	.byte 2 @ 108
	.byte 2 @ 109
	.byte 2 @ 110
	.byte 2 @ 111
	.byte 2 @ 112
	.byte 2 @ 113
	.byte 2 @ 114
	.byte 2 @ 115
	.byte 2 @ 116
	.byte 2 @ 117
	.byte 2 @ 118
	.byte 2 @ 119
	.byte 2 @ 120
	.byte 2 @ 121
	.byte 2 @ 122
	.byte 2 @ 123
	.byte 2 @ 124
	.byte 2 @ 125
	.byte 2 @ 126
	.byte 2 @ 127

.set KeySplitTable47, . - 0    @ | 48 | 57
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 2 @ 58
	.byte 2 @ 59
	.byte 2 @ 60
	.byte 2 @ 61
	.byte 2 @ 62
	.byte 2 @ 63
	.byte 2 @ 64
	.byte 2 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 2 @ 70
	.byte 2 @ 71
	.byte 2 @ 72
	.byte 2 @ 73
	.byte 2 @ 74
	.byte 2 @ 75
	.byte 2 @ 76
	.byte 2 @ 77
	.byte 2 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 2 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 2 @ 96
	.byte 2 @ 97
	.byte 2 @ 98
	.byte 2 @ 99
	.byte 2 @ 100
	.byte 2 @ 101
	.byte 2 @ 102
	.byte 2 @ 103
	.byte 2 @ 104
	.byte 2 @ 105
	.byte 2 @ 106
	.byte 2 @ 107
	.byte 2 @ 108
	.byte 2 @ 109
	.byte 2 @ 110
	.byte 2 @ 111
	.byte 2 @ 112
	.byte 2 @ 113
	.byte 2 @ 114
	.byte 2 @ 115
	.byte 2 @ 116
	.byte 2 @ 117
	.byte 2 @ 118
	.byte 2 @ 119
	.byte 2 @ 120
	.byte 2 @ 121
	.byte 2 @ 122
	.byte 2 @ 123
	.byte 2 @ 124
	.byte 2 @ 125
	.byte 2 @ 126
	.byte 2 @ 127

.set KeySplitTable48, . - 0    @ | 48 | 57 | 65 | 74
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 2 @ 58
	.byte 2 @ 59
	.byte 2 @ 60
	.byte 2 @ 61
	.byte 2 @ 62
	.byte 2 @ 63
	.byte 2 @ 64
	.byte 2 @ 65
	.byte 3 @ 66
	.byte 3 @ 67
	.byte 3 @ 68
	.byte 3 @ 69
	.byte 3 @ 70
	.byte 3 @ 71
	.byte 3 @ 72
	.byte 3 @ 73
	.byte 3 @ 74
	.byte 4 @ 75
	.byte 4 @ 76
	.byte 4 @ 77
	.byte 4 @ 78
	.byte 4 @ 79
	.byte 4 @ 80
	.byte 4 @ 81
	.byte 4 @ 82
	.byte 4 @ 83
	.byte 4 @ 84
	.byte 4 @ 85
	.byte 4 @ 86
	.byte 4 @ 87
	.byte 4 @ 88
	.byte 4 @ 89
	.byte 4 @ 90
	.byte 4 @ 91
	.byte 4 @ 92
	.byte 4 @ 93
	.byte 4 @ 94
	.byte 4 @ 95
	.byte 4 @ 96
	.byte 4 @ 97
	.byte 4 @ 98
	.byte 4 @ 99
	.byte 4 @ 100
	.byte 4 @ 101
	.byte 4 @ 102
	.byte 4 @ 103
	.byte 4 @ 104
	.byte 4 @ 105
	.byte 4 @ 106
	.byte 4 @ 107
	.byte 4 @ 108
	.byte 4 @ 109
	.byte 4 @ 110
	.byte 4 @ 111
	.byte 4 @ 112
	.byte 4 @ 113
	.byte 4 @ 114
	.byte 4 @ 115
	.byte 4 @ 116
	.byte 4 @ 117
	.byte 4 @ 118
	.byte 4 @ 119
	.byte 4 @ 120
	.byte 4 @ 121
	.byte 4 @ 122
	.byte 4 @ 123
	.byte 4 @ 124
	.byte 4 @ 125
	.byte 4 @ 126
	.byte 4 @ 127

.set KeySplitTable49, . - 0    @ | 60 | 65
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 0 @ 56
	.byte 0 @ 57
	.byte 0 @ 58
	.byte 0 @ 59
	.byte 0 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 1 @ 63
	.byte 1 @ 64
	.byte 1 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 2 @ 70
	.byte 2 @ 71
	.byte 2 @ 72
	.byte 2 @ 73
	.byte 2 @ 74
	.byte 2 @ 75
	.byte 2 @ 76
	.byte 2 @ 77
	.byte 2 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 2 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 2 @ 96
	.byte 2 @ 97
	.byte 2 @ 98
	.byte 2 @ 99
	.byte 2 @ 100
	.byte 2 @ 101
	.byte 2 @ 102
	.byte 2 @ 103
	.byte 2 @ 104
	.byte 2 @ 105
	.byte 2 @ 106
	.byte 2 @ 107
	.byte 2 @ 108
	.byte 2 @ 109
	.byte 2 @ 110
	.byte 2 @ 111
	.byte 2 @ 112
	.byte 2 @ 113
	.byte 2 @ 114
	.byte 2 @ 115
	.byte 2 @ 116
	.byte 2 @ 117
	.byte 2 @ 118
	.byte 2 @ 119
	.byte 2 @ 120
	.byte 2 @ 121
	.byte 2 @ 122
	.byte 2 @ 123
	.byte 2 @ 124
	.byte 2 @ 125
	.byte 2 @ 126
	.byte 2 @ 127


.set KeySplitTable50, . - 0    @ | 53 | 62
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 1 @ 54
	.byte 1 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 2 @ 63
	.byte 2 @ 64
	.byte 2 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 2 @ 70
	.byte 2 @ 71
	.byte 2 @ 72
	.byte 2 @ 73
	.byte 2 @ 74
	.byte 2 @ 75
	.byte 2 @ 76
	.byte 2 @ 77
	.byte 2 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 2 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 2 @ 96
	.byte 2 @ 97
	.byte 2 @ 98
	.byte 2 @ 99
	.byte 2 @ 100
	.byte 2 @ 101
	.byte 2 @ 102
	.byte 2 @ 103
	.byte 2 @ 104
	.byte 2 @ 105
	.byte 2 @ 106
	.byte 2 @ 107
	.byte 2 @ 108
	.byte 2 @ 109
	.byte 2 @ 110
	.byte 2 @ 111
	.byte 2 @ 112
	.byte 2 @ 113
	.byte 2 @ 114
	.byte 2 @ 115
	.byte 2 @ 116
	.byte 2 @ 117
	.byte 2 @ 118
	.byte 2 @ 119
	.byte 2 @ 120
	.byte 2 @ 121
	.byte 2 @ 122
	.byte 2 @ 123
	.byte 2 @ 124
	.byte 2 @ 125
	.byte 2 @ 126
	.byte 2 @ 127

.set KeySplitTable51, . - 0    @ | 69 | 76
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 0 @ 56
	.byte 0 @ 57
	.byte 0 @ 58
	.byte 0 @ 59
	.byte 0 @ 60
	.byte 0 @ 61
	.byte 0 @ 62
	.byte 0 @ 63
	.byte 0 @ 64
	.byte 0 @ 65
	.byte 0 @ 66
	.byte 0 @ 67
	.byte 0 @ 68
	.byte 0 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 2 @ 77
	.byte 2 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 2 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 2 @ 96
	.byte 2 @ 97
	.byte 2 @ 98
	.byte 2 @ 99
	.byte 2 @ 100
	.byte 2 @ 101
	.byte 2 @ 102
	.byte 2 @ 103
	.byte 2 @ 104
	.byte 2 @ 105
	.byte 2 @ 106
	.byte 2 @ 107
	.byte 2 @ 108
	.byte 2 @ 109
	.byte 2 @ 110
	.byte 2 @ 111
	.byte 2 @ 112
	.byte 2 @ 113
	.byte 2 @ 114
	.byte 2 @ 115
	.byte 2 @ 116
	.byte 2 @ 117
	.byte 2 @ 118
	.byte 2 @ 119
	.byte 2 @ 120
	.byte 2 @ 121
	.byte 2 @ 122
	.byte 2 @ 123
	.byte 2 @ 124
	.byte 2 @ 125
	.byte 2 @ 126
	.byte 2 @ 127

.set KeySplitTable52, . - 0    @ | 60 | 69
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 0 @ 56
	.byte 0 @ 57
	.byte 0 @ 58
	.byte 0 @ 59
	.byte 0 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 1 @ 63
	.byte 1 @ 64
	.byte 1 @ 65
	.byte 1 @ 66
	.byte 1 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 2 @ 70
	.byte 2 @ 71
	.byte 2 @ 72
	.byte 2 @ 73
	.byte 2 @ 74
	.byte 2 @ 75
	.byte 2 @ 76
	.byte 2 @ 77
	.byte 2 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 2 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 2 @ 96
	.byte 2 @ 97
	.byte 2 @ 98
	.byte 2 @ 99
	.byte 2 @ 100
	.byte 2 @ 101
	.byte 2 @ 102
	.byte 2 @ 103
	.byte 2 @ 104
	.byte 2 @ 105
	.byte 2 @ 106
	.byte 2 @ 107
	.byte 2 @ 108
	.byte 2 @ 109
	.byte 2 @ 110
	.byte 2 @ 111
	.byte 2 @ 112
	.byte 2 @ 113
	.byte 2 @ 114
	.byte 2 @ 115
	.byte 2 @ 116
	.byte 2 @ 117
	.byte 2 @ 118
	.byte 2 @ 119
	.byte 2 @ 120
	.byte 2 @ 121
	.byte 2 @ 122
	.byte 2 @ 123
	.byte 2 @ 124
	.byte 2 @ 125
	.byte 2 @ 126
	.byte 2 @ 127

.set KeySplitTable53, . - 0    @ | 65 | 74 | 81
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 0 @ 56
	.byte 0 @ 57
	.byte 0 @ 58
	.byte 0 @ 59
	.byte 0 @ 60
	.byte 0 @ 61
	.byte 0 @ 62
	.byte 0 @ 63
	.byte 0 @ 64
	.byte 0 @ 65
	.byte 1 @ 66
	.byte 1 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 2 @ 75
	.byte 2 @ 76
	.byte 2 @ 77
	.byte 2 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 3 @ 82
	.byte 3 @ 83
	.byte 3 @ 84
	.byte 3 @ 85
	.byte 3 @ 86
	.byte 3 @ 87
	.byte 3 @ 88
	.byte 3 @ 89
	.byte 3 @ 90
	.byte 3 @ 91
	.byte 3 @ 92
	.byte 3 @ 93
	.byte 3 @ 94
	.byte 3 @ 95
	.byte 3 @ 96
	.byte 3 @ 97
	.byte 3 @ 98
	.byte 3 @ 99
	.byte 3 @ 100
	.byte 3 @ 101
	.byte 3 @ 102
	.byte 3 @ 103
	.byte 3 @ 104
	.byte 3 @ 105
	.byte 3 @ 106
	.byte 3 @ 107
	.byte 3 @ 108
	.byte 3 @ 109
	.byte 3 @ 110
	.byte 3 @ 111
	.byte 3 @ 112
	.byte 3 @ 113
	.byte 3 @ 114
	.byte 3 @ 115
	.byte 3 @ 116
	.byte 3 @ 117
	.byte 3 @ 118
	.byte 3 @ 119
	.byte 3 @ 120
	.byte 3 @ 121
	.byte 3 @ 122
	.byte 3 @ 123
	.byte 3 @ 124
	.byte 3 @ 125
	.byte 3 @ 126
	.byte 3 @ 127

.set KeySplitTable54, . - 0    @ | 45 | 53
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 1 @ 46
	.byte 1 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 1 @ 51
	.byte 1 @ 52
	.byte 1 @ 53
	.byte 2 @ 54
	.byte 2 @ 55
	.byte 2 @ 56
	.byte 2 @ 57
	.byte 2 @ 58
	.byte 2 @ 59
	.byte 2 @ 60
	.byte 2 @ 61
	.byte 2 @ 62
	.byte 2 @ 63
	.byte 2 @ 64
	.byte 2 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 2 @ 70
	.byte 2 @ 71
	.byte 2 @ 72
	.byte 2 @ 73
	.byte 2 @ 74
	.byte 2 @ 75
	.byte 2 @ 76
	.byte 2 @ 77
	.byte 2 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 2 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 2 @ 96
	.byte 2 @ 97
	.byte 2 @ 98
	.byte 2 @ 99
	.byte 2 @ 100
	.byte 2 @ 101
	.byte 2 @ 102
	.byte 2 @ 103
	.byte 2 @ 104
	.byte 2 @ 105
	.byte 2 @ 106
	.byte 2 @ 107
	.byte 2 @ 108
	.byte 2 @ 109
	.byte 2 @ 110
	.byte 2 @ 111
	.byte 2 @ 112
	.byte 2 @ 113
	.byte 2 @ 114
	.byte 2 @ 115
	.byte 2 @ 116
	.byte 2 @ 117
	.byte 2 @ 118
	.byte 2 @ 119
	.byte 2 @ 120
	.byte 2 @ 121
	.byte 2 @ 122
	.byte 2 @ 123
	.byte 2 @ 124
	.byte 2 @ 125
	.byte 2 @ 126
	.byte 2 @ 127

.set KeySplitTable55, . - 0    @ | 67 | 76 | 82
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 0 @ 56
	.byte 0 @ 57
	.byte 0 @ 58
	.byte 0 @ 59
	.byte 0 @ 60
	.byte 0 @ 61
	.byte 0 @ 62
	.byte 0 @ 63
	.byte 0 @ 64
	.byte 0 @ 65
	.byte 0 @ 66
	.byte 0 @ 67
	.byte 1 @ 68
	.byte 1 @ 69
	.byte 1 @ 70
	.byte 1 @ 71
	.byte 1 @ 72
	.byte 1 @ 73
	.byte 1 @ 74
	.byte 1 @ 75
	.byte 1 @ 76
	.byte 2 @ 77
	.byte 2 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 3 @ 83
	.byte 3 @ 84
	.byte 3 @ 85
	.byte 3 @ 86
	.byte 3 @ 87
	.byte 3 @ 88
	.byte 3 @ 89
	.byte 3 @ 90
	.byte 3 @ 91
	.byte 3 @ 92
	.byte 3 @ 93
	.byte 3 @ 94
	.byte 3 @ 95
	.byte 3 @ 96
	.byte 3 @ 97
	.byte 3 @ 98
	.byte 3 @ 99
	.byte 3 @ 100
	.byte 3 @ 101
	.byte 3 @ 102
	.byte 3 @ 103
	.byte 3 @ 104
	.byte 3 @ 105
	.byte 3 @ 106
	.byte 3 @ 107
	.byte 3 @ 108
	.byte 3 @ 109
	.byte 3 @ 110
	.byte 3 @ 111
	.byte 3 @ 112
	.byte 3 @ 113
	.byte 3 @ 114
	.byte 3 @ 115
	.byte 3 @ 116
	.byte 3 @ 117
	.byte 3 @ 118
	.byte 3 @ 119
	.byte 3 @ 120
	.byte 3 @ 121
	.byte 3 @ 122
	.byte 3 @ 123
	.byte 3 @ 124
	.byte 3 @ 125
	.byte 3 @ 126
	.byte 3 @ 127

.set KeySplitTable56, . - 0    @ | 57 | 67
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 0 @ 56
	.byte 0 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 1 @ 63
	.byte 1 @ 64
	.byte 1 @ 65
	.byte 1 @ 66
	.byte 1 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 2 @ 70
	.byte 2 @ 71
	.byte 2 @ 72
	.byte 2 @ 73
	.byte 2 @ 74
	.byte 2 @ 75
	.byte 2 @ 76
	.byte 2 @ 77
	.byte 2 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 2 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 2 @ 96
	.byte 2 @ 97
	.byte 2 @ 98
	.byte 2 @ 99
	.byte 2 @ 100
	.byte 2 @ 101
	.byte 2 @ 102
	.byte 2 @ 103
	.byte 2 @ 104
	.byte 2 @ 105
	.byte 2 @ 106
	.byte 2 @ 107
	.byte 2 @ 108
	.byte 2 @ 109
	.byte 2 @ 110
	.byte 2 @ 111
	.byte 2 @ 112
	.byte 2 @ 113
	.byte 2 @ 114
	.byte 2 @ 115
	.byte 2 @ 116
	.byte 2 @ 117
	.byte 2 @ 118
	.byte 2 @ 119
	.byte 2 @ 120
	.byte 2 @ 121
	.byte 2 @ 122
	.byte 2 @ 123
	.byte 2 @ 124
	.byte 2 @ 125
	.byte 2 @ 126
	.byte 2 @ 127

.set KeySplitTable57, . - 0    @ | 55 | 64
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 0 @ 42
	.byte 0 @ 43
	.byte 0 @ 44
	.byte 0 @ 45
	.byte 0 @ 46
	.byte 0 @ 47
	.byte 0 @ 48
	.byte 0 @ 49
	.byte 0 @ 50
	.byte 0 @ 51
	.byte 0 @ 52
	.byte 0 @ 53
	.byte 0 @ 54
	.byte 0 @ 55
	.byte 1 @ 56
	.byte 1 @ 57
	.byte 1 @ 58
	.byte 1 @ 59
	.byte 1 @ 60
	.byte 1 @ 61
	.byte 1 @ 62
	.byte 1 @ 63
	.byte 1 @ 64
	.byte 2 @ 65
	.byte 2 @ 66
	.byte 2 @ 67
	.byte 2 @ 68
	.byte 2 @ 69
	.byte 2 @ 70
	.byte 2 @ 71
	.byte 2 @ 72
	.byte 2 @ 73
	.byte 2 @ 74
	.byte 2 @ 75
	.byte 2 @ 76
	.byte 2 @ 77
	.byte 2 @ 78
	.byte 2 @ 79
	.byte 2 @ 80
	.byte 2 @ 81
	.byte 2 @ 82
	.byte 2 @ 83
	.byte 2 @ 84
	.byte 2 @ 85
	.byte 2 @ 86
	.byte 2 @ 87
	.byte 2 @ 88
	.byte 2 @ 89
	.byte 2 @ 90
	.byte 2 @ 91
	.byte 2 @ 92
	.byte 2 @ 93
	.byte 2 @ 94
	.byte 2 @ 95
	.byte 2 @ 96
	.byte 2 @ 97
	.byte 2 @ 98
	.byte 2 @ 99
	.byte 2 @ 100
	.byte 2 @ 101
	.byte 2 @ 102
	.byte 2 @ 103
	.byte 2 @ 104
	.byte 2 @ 105
	.byte 2 @ 106
	.byte 2 @ 107
	.byte 2 @ 108
	.byte 2 @ 109
	.byte 2 @ 110
	.byte 2 @ 111
	.byte 2 @ 112
	.byte 2 @ 113
	.byte 2 @ 114
	.byte 2 @ 115
	.byte 2 @ 116
	.byte 2 @ 117
	.byte 2 @ 118
	.byte 2 @ 119
	.byte 2 @ 120
	.byte 2 @ 121
	.byte 2 @ 122
	.byte 2 @ 123
	.byte 2 @ 124
	.byte 2 @ 125
	.byte 2 @ 126
	.byte 2 @ 127

.set KeySplitTable58, . - 0    @ | 41 | 50 | 59 | 67 | 76 | 84
	.byte 0 @  0
	.byte 0 @  1
	.byte 0 @  2
	.byte 0 @  3
	.byte 0 @  4
	.byte 0 @  5
	.byte 0 @  6
	.byte 0 @  7
	.byte 0 @  8
	.byte 0 @  9
	.byte 0 @ 10
	.byte 0 @ 11
	.byte 0 @ 12
	.byte 0 @ 13
	.byte 0 @ 14
	.byte 0 @ 15
	.byte 0 @ 16
	.byte 0 @ 17
	.byte 0 @ 18
	.byte 0 @ 19
	.byte 0 @ 20
	.byte 0 @ 21
	.byte 0 @ 22
	.byte 0 @ 23
	.byte 0 @ 24
	.byte 0 @ 25
	.byte 0 @ 26
	.byte 0 @ 27
	.byte 0 @ 28
	.byte 0 @ 29
	.byte 0 @ 30
	.byte 0 @ 31
	.byte 0 @ 32
	.byte 0 @ 33
	.byte 0 @ 34
	.byte 0 @ 35
	.byte 0 @ 36
	.byte 0 @ 37
	.byte 0 @ 38
	.byte 0 @ 39
	.byte 0 @ 40
	.byte 0 @ 41
	.byte 1 @ 42
	.byte 1 @ 43
	.byte 1 @ 44
	.byte 1 @ 45
	.byte 1 @ 46
	.byte 1 @ 47
	.byte 1 @ 48
	.byte 1 @ 49
	.byte 1 @ 50
	.byte 2 @ 51
	.byte 2 @ 52
	.byte 2 @ 53
	.byte 2 @ 54
	.byte 2 @ 55
	.byte 2 @ 56
	.byte 2 @ 57
	.byte 2 @ 58
	.byte 2 @ 59
	.byte 3 @ 60
	.byte 3 @ 61
	.byte 3 @ 62
	.byte 3 @ 63
	.byte 3 @ 64
	.byte 3 @ 65
	.byte 3 @ 66
	.byte 3 @ 67
	.byte 4 @ 68
	.byte 4 @ 69
	.byte 4 @ 70
	.byte 4 @ 71
	.byte 4 @ 72
	.byte 4 @ 73
	.byte 4 @ 74
	.byte 4 @ 75
	.byte 4 @ 76
	.byte 5 @ 77
	.byte 5 @ 78
	.byte 5 @ 79
	.byte 5 @ 80
	.byte 5 @ 81
	.byte 5 @ 82
	.byte 5 @ 83
	.byte 5 @ 84
	.byte 6 @ 85
	.byte 6 @ 86
	.byte 6 @ 87
	.byte 6 @ 88
	.byte 6 @ 89
	.byte 6 @ 90
	.byte 6 @ 91
	.byte 6 @ 92
	.byte 6 @ 93
	.byte 6 @ 94
	.byte 6 @ 95
	.byte 6 @ 96
	.byte 6 @ 97
	.byte 6 @ 98
	.byte 6 @ 99
	.byte 6 @ 100
	.byte 6 @ 101
	.byte 6 @ 102
	.byte 6 @ 103
	.byte 6 @ 104
	.byte 6 @ 105
	.byte 6 @ 106
	.byte 6 @ 107
	.byte 6 @ 108
	.byte 6 @ 109
	.byte 6 @ 110
	.byte 6 @ 111
	.byte 6 @ 112
	.byte 6 @ 113
	.byte 6 @ 114
	.byte 6 @ 115
	.byte 6 @ 116
	.byte 6 @ 117
	.byte 6 @ 118
	.byte 6 @ 119
	.byte 6 @ 120
	.byte 6 @ 121
	.byte 6 @ 122
	.byte 6 @ 123
	.byte 6 @ 124
	.byte 6 @ 125
	.byte 6 @ 126
	.byte 6 @ 127

.align 2
JohtoWave_dp_016bongo::
.incbin "sound/johto_samples.pcm", 0, 1580

.align 2
JohtoWave_dp_053clap::
.incbin "sound/johto_samples.pcm", 1580, 4560

.align 2
JohtoWave_dp_060conga::
.incbin "sound/johto_samples.pcm", 6140, 2220

.align 2
JohtoWave_dp_093snare::
.incbin "sound/johto_samples.pcm", 8360, 6536

.align 2
JohtoWave_dp_808snare_16::
.incbin "sound/johto_samples.pcm", 14896, 2188

.align 2
JohtoWave_dp_altosax_c3_16::
.incbin "sound/johto_samples.pcm", 17084, 5480

.align 2
JohtoWave_dp_bass2::
.incbin "sound/johto_samples.pcm", 22564, 4480

.align 2
JohtoWave_dp_bassdr1::
.incbin "sound/johto_samples.pcm", 27044, 2928

.align 2
JohtoWave_dp_bassdr2_16::
.incbin "sound/johto_samples.pcm", 29972, 3464

.align 2
JohtoWave_dp_cabassa_16::
.incbin "sound/johto_samples.pcm", 33436, 2252

.align 2
JohtoWave_dp_clean_gt_c3_16::
.incbin "sound/johto_samples.pcm", 35688, 2032

.align 2
JohtoWave_dp_disgt_c2_16::
.incbin "sound/johto_samples.pcm", 37720, 10436

.align 2
JohtoWave_dp_disgt_e1_16::
.incbin "sound/johto_samples.pcm", 48156, 9008

.align 2
JohtoWave_dp_disgt_e3_16::
.incbin "sound/johto_samples.pcm", 57164, 4384

.align 2
JohtoWave_dp_disgt_e4_16::
.incbin "sound/johto_samples.pcm", 61548, 4908

.align 2
JohtoWave_dp_explosion::
.incbin "sound/johto_samples.pcm", 66456, 2540

.align 2
JohtoWave_dp_handclup1::
.incbin "sound/johto_samples.pcm", 68996, 2588

.align 2
JohtoWave_dp_mute_conga_16::
.incbin "sound/johto_samples.pcm", 71584, 764

.align 2
JohtoWave_dp_oct_snare_16::
.incbin "sound/johto_samples.pcm", 72348, 2660

.align 2
JohtoWave_dp_orchhitmajor60::
.incbin "sound/johto_samples.pcm", 75008, 12992

.align 2
JohtoWave_dp_orchhitminor60::
.incbin "sound/johto_samples.pcm", 88000, 12840

.align 2
JohtoWave_dp_org5_c3_16::
.incbin "sound/johto_samples.pcm", 100840, 2216

.align 2
JohtoWave_dp_reverscyn_16::
.incbin "sound/johto_samples.pcm", 103056, 3656

.align 2
JohtoWave_dp_ridecap::
.incbin "sound/johto_samples.pcm", 106712, 6928

.align 2
JohtoWave_dp_ridecynbal::
.incbin "sound/johto_samples.pcm", 113640, 3240

.align 2
JohtoWave_dp_rim1_roop::
.incbin "sound/johto_samples.pcm", 116880, 3136

.align 2
JohtoWave_dp_sawtoothlead60::
.incbin "sound/johto_samples.pcm", 120016, 12756

.align 2
JohtoWave_dp_sheiker::
.incbin "sound/johto_samples.pcm", 132772, 3468

.align 2
JohtoWave_dp_slapbass_c1_16::
.incbin "sound/johto_samples.pcm", 136240, 6276

.align 2
JohtoWave_dp_sne2_loop::
.incbin "sound/johto_samples.pcm", 142516, 2120

.align 2
JohtoWave_dp_sopranochoir60::
.incbin "sound/johto_samples.pcm", 144636, 5416

.align 2
JohtoWave_dp_spearpillarwind60::
.incbin "sound/johto_samples.pcm", 150052, 12944

.align 2
JohtoWave_dp_synbass1_c2_16::
.incbin "sound/johto_samples.pcm", 162996, 408

.align 2
JohtoWave_dp_synbass2_c1_16::
.incbin "sound/johto_samples.pcm", 163404, 3936

.align 2
JohtoWave_dp_synthkick::
.incbin "sound/johto_samples.pcm", 167340, 1100

.align 2
JohtoWave_dp_synthsnare::
.incbin "sound/johto_samples.pcm", 168440, 3092

.align 2
JohtoWave_dp_tambourine_16::
.incbin "sound/johto_samples.pcm", 171532, 3192

.align 2
JohtoWave_dp_tenorchoir48::
.incbin "sound/johto_samples.pcm", 174724, 5128

.align 2
JohtoWave_dp_timpany_as_16::
.incbin "sound/johto_samples.pcm", 179852, 2656

.align 2
JohtoWave_dp_timpany_e_16::
.incbin "sound/johto_samples.pcm", 182508, 4692

.align 2
JohtoWave_dp_tom1_16::
.incbin "sound/johto_samples.pcm", 187200, 3916

.align 2
JohtoWave_dp_tp_b4_16::
.incbin "sound/johto_samples.pcm", 191116, 3920

.align 2
JohtoWave_dp_tp_cs3_16::
.incbin "sound/johto_samples.pcm", 195036, 4028

.align 2
JohtoWave_dp_tp_cs4_16::
.incbin "sound/johto_samples.pcm", 199064, 4008

.align 2
JohtoWave_dp_triangle_16::
.incbin "sound/johto_samples.pcm", 203072, 3444

.align 2
JohtoWave_dp_trombone_c2_16::
.incbin "sound/johto_samples.pcm", 206516, 2544

.align 2
JohtoWave_dp_trombone_c3_16::
.incbin "sound/johto_samples.pcm", 209060, 3064

.align 2
JohtoWave_dp_trombone_c4_16::
.incbin "sound/johto_samples.pcm", 212124, 2456

.align 2
JohtoWave_dp_whistle_c5_16::
.incbin "sound/johto_samples.pcm", 214580, 5004

.align 2
JohtoWave_dp_woodbass_d3_16::
.incbin "sound/johto_samples.pcm", 219584, 1508

.align 2
JohtoWave_hg_000uprigc2::
.incbin "sound/johto_samples.pcm", 221092, 2820

.align 2
JohtoWave_hg_001uprigc3::
.incbin "sound/johto_samples.pcm", 223912, 1940

.align 2
JohtoWave_hg_002accorc3::
.incbin "sound/johto_samples.pcm", 225852, 4024

.align 2
JohtoWave_hg_003accorc4::
.incbin "sound/johto_samples.pcm", 229876, 4368

.align 2
JohtoWave_hg_004accorc5::
.incbin "sound/johto_samples.pcm", 234244, 3284

.align 2
JohtoWave_hg_005pnoffc4::
.incbin "sound/johto_samples.pcm", 237528, 3432

.align 2
JohtoWave_hg_006pnoffc5::
.incbin "sound/johto_samples.pcm", 240960, 3700

.align 2
JohtoWave_hg_010bsna3::
.incbin "sound/johto_samples.pcm", 244660, 2628

.align 2
JohtoWave_hg_011bsnc3::
.incbin "sound/johto_samples.pcm", 247288, 2596

.align 2
JohtoWave_hg_012bsne2::
.incbin "sound/johto_samples.pcm", 249884, 1436

.align 2
JohtoWave_hg_014fhsolob4::
.incbin "sound/johto_samples.pcm", 251320, 3060

.align 2
JohtoWave_hg_015fhsolod4::
.incbin "sound/johto_samples.pcm", 254380, 3372

.align 2
JohtoWave_hg_016fhsolof3::
.incbin "sound/johto_samples.pcm", 257752, 3500

.align 2
JohtoWave_hg_019celloc4::
.incbin "sound/johto_samples.pcm", 261252, 3112

.align 2
JohtoWave_hg_020celloe3::
.incbin "sound/johto_samples.pcm", 264364, 2964

.align 2
JohtoWave_hg_021cellog2::
.incbin "sound/johto_samples.pcm", 267328, 2884

.align 2
JohtoWave_hg_022china::
.incbin "sound/johto_samples.pcm", 270212, 3440

.align 2
JohtoWave_hg_023claric5::
.incbin "sound/johto_samples.pcm", 273652, 3384

.align 2
JohtoWave_hg_024clarie4::
.incbin "sound/johto_samples.pcm", 277036, 2412

.align 2
JohtoWave_hg_025clarig3::
.incbin "sound/johto_samples.pcm", 279448, 2560

.align 2
JohtoWave_hg_027cleanc5::
.incbin "sound/johto_samples.pcm", 282008, 3536

.align 2
JohtoWave_hg_028cleane4::
.incbin "sound/johto_samples.pcm", 285544, 2612

.align 2
JohtoWave_hg_029cleang2::
.incbin "sound/johto_samples.pcm", 288156, 2092

.align 2
JohtoWave_hg_030cleang3::
.incbin "sound/johto_samples.pcm", 290248, 3000

.align 2
JohtoWave_hg_031cowbl::
.incbin "sound/johto_samples.pcm", 293248, 3084

.align 2
JohtoWave_hg_032crash::
.incbin "sound/johto_samples.pcm", 296332, 5312

.align 2
JohtoWave_hg_033orccym::
.incbin "sound/johto_samples.pcm", 301644, 4808

.align 2
JohtoWave_hg_038drawbc3::
.incbin "sound/johto_samples.pcm", 306452, 2728

.align 2
JohtoWave_hg_039drawbc4::
.incbin "sound/johto_samples.pcm", 309180, 3388

.align 2
JohtoWave_hg_040drawbc5::
.incbin "sound/johto_samples.pcm", 312568, 3068

.align 2
JohtoWave_hg_041ampega2::
.incbin "sound/johto_samples.pcm", 315636, 1316

.align 2
JohtoWave_hg_042ampega3::
.incbin "sound/johto_samples.pcm", 316952, 1328

.align 2
JohtoWave_hg_043rhodc4::
.incbin "sound/johto_samples.pcm", 318280, 1564

.align 2
JohtoWave_hg_044rhodc5::
.incbin "sound/johto_samples.pcm", 319844, 2412

.align 2
JohtoWave_hg_046fhnsb4::
.incbin "sound/johto_samples.pcm", 322256, 2012

.align 2
JohtoWave_hg_047fhnsd4::
.incbin "sound/johto_samples.pcm", 324268, 4820

.align 2
JohtoWave_hg_048fhnsf3::
.incbin "sound/johto_samples.pcm", 329088, 3596

.align 2
JohtoWave_hg_049glocknc4::
.incbin "sound/johto_samples.pcm", 332684, 4384

.align 2
JohtoWave_hg_050glocknc5::
.incbin "sound/johto_samples.pcm", 337068, 5044

.align 2
JohtoWave_hg_051pnoc2::
.incbin "sound/johto_samples.pcm", 342112, 2420

.align 2
JohtoWave_hg_052pnoc3::
.incbin "sound/johto_samples.pcm", 344532, 2288

.align 2
JohtoWave_hg_053pnoc4::
.incbin "sound/johto_samples.pcm", 346820, 2832

.align 2
JohtoWave_hg_054pnoc5::
.incbin "sound/johto_samples.pcm", 349652, 2512

.align 2
JohtoWave_hg_055pnoc6::
.incbin "sound/johto_samples.pcm", 352164, 2896

.align 2
JohtoWave_hg_058harpc3::
.incbin "sound/johto_samples.pcm", 355060, 1432

.align 2
JohtoWave_hg_059harpc4::
.incbin "sound/johto_samples.pcm", 356492, 1328

.align 2
JohtoWave_hg_060harpc5::
.incbin "sound/johto_samples.pcm", 357820, 2388

.align 2
JohtoWave_hg_062chh::
.incbin "sound/johto_samples.pcm", 360208, 3816

.align 2
JohtoWave_hg_063ohh::
.incbin "sound/johto_samples.pcm", 364024, 5052

.align 2
JohtoWave_hg_065kotoa4::
.incbin "sound/johto_samples.pcm", 369076, 4196

.align 2
JohtoWave_hg_066kotoc4::
.incbin "sound/johto_samples.pcm", 373272, 3316

.align 2
JohtoWave_hg_067kotoe3::
.incbin "sound/johto_samples.pcm", 376588, 3320

.align 2
JohtoWave_hg_068marimc4::
.incbin "sound/johto_samples.pcm", 379908, 3048

.align 2
JohtoWave_hg_069marimc5::
.incbin "sound/johto_samples.pcm", 382956, 2428

.align 2
JohtoWave_hg_070marimc6::
.incbin "sound/johto_samples.pcm", 385384, 2644

.align 2
JohtoWave_hg_071musboxc4::
.incbin "sound/johto_samples.pcm", 388028, 4152

.align 2
JohtoWave_hg_072musboxc5::
.incbin "sound/johto_samples.pcm", 392180, 3064

.align 2
JohtoWave_hg_073musboxc6::
.incbin "sound/johto_samples.pcm", 395244, 3092

.align 2
JohtoWave_hg_075nylonc5::
.incbin "sound/johto_samples.pcm", 398336, 4224

.align 2
JohtoWave_hg_076nylone4::
.incbin "sound/johto_samples.pcm", 402560, 3224

.align 2
JohtoWave_hg_077nylong2::
.incbin "sound/johto_samples.pcm", 405784, 2776

.align 2
JohtoWave_hg_078nylong3::
.incbin "sound/johto_samples.pcm", 408560, 3048

.align 2
JohtoWave_hg_079oboea5::
.incbin "sound/johto_samples.pcm", 411608, 2516

.align 2
JohtoWave_hg_080oboec5::
.incbin "sound/johto_samples.pcm", 414124, 2852

.align 2
JohtoWave_hg_081oboee4::
.incbin "sound/johto_samples.pcm", 416976, 2716

.align 2
JohtoWave_hg_082octpnoc2::
.incbin "sound/johto_samples.pcm", 419692, 2376

.align 2
JohtoWave_hg_083octpnoc3::
.incbin "sound/johto_samples.pcm", 422068, 2336

.align 2
JohtoWave_hg_084octpnoc4::
.incbin "sound/johto_samples.pcm", 424404, 2392

.align 2
JohtoWave_hg_085octpnoc5::
.incbin "sound/johto_samples.pcm", 426796, 2384

.align 2
JohtoWave_hg_086orchitc4::
.incbin "sound/johto_samples.pcm", 429180, 4012

.align 2
JohtoWave_hg_087orchitc5::
.incbin "sound/johto_samples.pcm", 433192, 4776

.align 2
JohtoWave_hg_088orchitc6::
.incbin "sound/johto_samples.pcm", 437968, 5276

.align 2
JohtoWave_hg_089orchitg5::
.incbin "sound/johto_samples.pcm", 443244, 3436

.align 2
JohtoWave_hg_091jazorgc3::
.incbin "sound/johto_samples.pcm", 446680, 2072

.align 2
JohtoWave_hg_092jazorgc4::
.incbin "sound/johto_samples.pcm", 448752, 2036

.align 2
JohtoWave_hg_093jazorgc5::
.incbin "sound/johto_samples.pcm", 450788, 2832

.align 2
JohtoWave_hg_094flt1a4::
.incbin "sound/johto_samples.pcm", 453620, 2380

.align 2
JohtoWave_hg_095flt1c4::
.incbin "sound/johto_samples.pcm", 456000, 1936

.align 2
JohtoWave_hg_096flt1c6::
.incbin "sound/johto_samples.pcm", 457936, 3200

.align 2
JohtoWave_hg_097flt1f5::
.incbin "sound/johto_samples.pcm", 461136, 2628

.align 2
JohtoWave_hg_098pizza4::
.incbin "sound/johto_samples.pcm", 463764, 2272

.align 2
JohtoWave_hg_099pizzc4::
.incbin "sound/johto_samples.pcm", 466036, 2364

.align 2
JohtoWave_hg_100pizze3::
.incbin "sound/johto_samples.pcm", 468400, 1968

.align 2
JohtoWave_hg_101pizzf5::
.incbin "sound/johto_samples.pcm", 470368, 2644

.align 2
JohtoWave_hg_102pizzg2::
.incbin "sound/johto_samples.pcm", 473012, 2080

.align 2
JohtoWave_hg_114splash::
.incbin "sound/johto_samples.pcm", 475092, 4780

.align 2
JohtoWave_hg_115martinc5::
.incbin "sound/johto_samples.pcm", 479872, 3612

.align 2
JohtoWave_hg_116martine4::
.incbin "sound/johto_samples.pcm", 483484, 3468

.align 2
JohtoWave_hg_117marting2::
.incbin "sound/johto_samples.pcm", 486952, 2772

.align 2
JohtoWave_hg_118marting3::
.incbin "sound/johto_samples.pcm", 489724, 3624

.align 2
JohtoWave_hg_119str1a4::
.incbin "sound/johto_samples.pcm", 493348, 9196

.align 2
JohtoWave_hg_120str1c4::
.incbin "sound/johto_samples.pcm", 502544, 3036

.align 2
JohtoWave_hg_121str1c6::
.incbin "sound/johto_samples.pcm", 505580, 4056

.align 2
JohtoWave_hg_122str1f5::
.incbin "sound/johto_samples.pcm", 509636, 4040

.align 2
JohtoWave_hg_123elastkc2::
.incbin "sound/johto_samples.pcm", 513676, 3472

.align 2
JohtoWave_hg_124elastkc3::
.incbin "sound/johto_samples.pcm", 517148, 3380

.align 2
JohtoWave_hg_125squarc4::
.incbin "sound/johto_samples.pcm", 520528, 3648

.align 2
JohtoWave_hg_126squarc5::
.incbin "sound/johto_samples.pcm", 524176, 4004

.align 2
JohtoWave_hg_127squarc6::
.incbin "sound/johto_samples.pcm", 528180, 3800

.align 2
JohtoWave_hg_128jdruml::
.incbin "sound/johto_samples.pcm", 531980, 3628

.align 2
JohtoWave_hg_129jdrumm::
.incbin "sound/johto_samples.pcm", 535608, 2868

.align 2
JohtoWave_hg_130jdrumh::
.incbin "sound/johto_samples.pcm", 538476, 3768

.align 2
JohtoWave_hg_132timpc4::
.incbin "sound/johto_samples.pcm", 542244, 2288

.align 2
JohtoWave_hg_133timpg3::
.incbin "sound/johto_samples.pcm", 544532, 2176

.align 2
JohtoWave_hg_134timpg4::
.incbin "sound/johto_samples.pcm", 546708, 2168

.align 2
JohtoWave_hg_135tom::
.incbin "sound/johto_samples.pcm", 548876, 4808

.align 2
JohtoWave_hg_136tom::
.incbin "sound/johto_samples.pcm", 553684, 5140

.align 2
JohtoWave_hg_137tom::
.incbin "sound/johto_samples.pcm", 558824, 5792

.align 2
JohtoWave_hg_138tom::
.incbin "sound/johto_samples.pcm", 564616, 5732

.align 2
JohtoWave_hg_140tbnc4::
.incbin "sound/johto_samples.pcm", 570348, 3732

.align 2
JohtoWave_hg_141tbne3::
.incbin "sound/johto_samples.pcm", 574080, 3560

.align 2
JohtoWave_hg_142tbng2::
.incbin "sound/johto_samples.pcm", 577640, 3940

.align 2
JohtoWave_hg_143tpta4::
.incbin "sound/johto_samples.pcm", 581580, 8208

.align 2
JohtoWave_hg_144tptc4::
.incbin "sound/johto_samples.pcm", 589788, 3548

.align 2
JohtoWave_hg_145tptg5::
.incbin "sound/johto_samples.pcm", 593336, 8248

.align 2
JohtoWave_hg_146tbellc5::
.incbin "sound/johto_samples.pcm", 601584, 3076

.align 2
JohtoWave_hg_147tbellg4::
.incbin "sound/johto_samples.pcm", 604660, 3592

.align 2
JohtoWave_hg_148vibrc4::
.incbin "sound/johto_samples.pcm", 608252, 2996

.align 2
JohtoWave_hg_149vibrc5::
.incbin "sound/johto_samples.pcm", 611248, 2352

.align 2
JohtoWave_hg_150violna5::
.incbin "sound/johto_samples.pcm", 613600, 8888

.align 2
JohtoWave_hg_151violnc5::
.incbin "sound/johto_samples.pcm", 622488, 2720

.align 2
JohtoWave_hg_152violne4::
.incbin "sound/johto_samples.pcm", 625208, 3132

.align 2
JohtoWave_hg_155xylo1a4::
.incbin "sound/johto_samples.pcm", 628340, 3564

.align 2
JohtoWave_hg_156xylo1c4::
.incbin "sound/johto_samples.pcm", 631904, 3084

.align 2
JohtoWave_hg_157xylo1f5::
.incbin "sound/johto_samples.pcm", 634988, 3632

.align 2
JohtoWave_hg_choirc5::
.incbin "sound/johto_samples.pcm", 638620, 3244

.align 2
JohtoWave_hg_hoohclap::
.incbin "sound/johto_samples.pcm", 641864, 2512

.align 2
JohtoWave_hg_hyoshigi::
.incbin "sound/johto_samples.pcm", 644376, 4680

.align 2
JohtoWave_hg_jinglebell::
.incbin "sound/johto_samples.pcm", 649056, 6596

.align 2
JohtoWave_hg_kodaiko::
.incbin "sound/johto_samples.pcm", 655652, 3204

.align 2
JohtoWave_hg_pno4a2::
.incbin "sound/johto_samples.pcm", 658856, 2496

.align 2
JohtoWave_hg_pno4b4::
.incbin "sound/johto_samples.pcm", 661352, 3488

.align 2
JohtoWave_hg_pno4c2::
.incbin "sound/johto_samples.pcm", 664840, 3532

.align 2
JohtoWave_hg_pno4d4::
.incbin "sound/johto_samples.pcm", 668372, 3324

.align 2
JohtoWave_hg_pno4e6::
.incbin "sound/johto_samples.pcm", 671696, 3376

.align 2
JohtoWave_hg_pno4f3::
.incbin "sound/johto_samples.pcm", 675072, 3336

.align 2
JohtoWave_hg_pno4g5::
.incbin "sound/johto_samples.pcm", 678408, 3428

.align 2
JohtoWave_hg_shamisenas3::
.incbin "sound/johto_samples.pcm", 681836, 4292

.align 2
JohtoWave_hg_shamisend3::
.incbin "sound/johto_samples.pcm", 686128, 4192

.align 2
JohtoWave_hg_shamiseng4::
.incbin "sound/johto_samples.pcm", 690320, 4748

.align 2
JohtoWave_hg_tsuzumi::
.incbin "sound/johto_samples.pcm", 695068, 2668

.align 2
JohtoWave_purenoise::
.incbin "sound/johto_samples.pcm", 697736, 10016

.align 2
JohtoWave_puresquare_12::
.incbin "sound/johto_samples.pcm", 707752, 276

.align 2
JohtoWave_puresquare_37::
.incbin "sound/johto_samples.pcm", 708028, 276

.align 2
JohtoWave_puresquare_50::
.incbin "sound/johto_samples.pcm", 708304, 276

.align 2
JohtoWave_sc88pro_bubbles::
.incbin "sound/johto_samples.pcm", 708580, 4112

.align 2
JohtoWave_sc88pro_square_wave::
.incbin "sound/johto_samples.pcm", 712692, 7188

.align 2
JohtoWave_sc88pro_wind::
.incbin "sound/johto_samples.pcm", 719880, 4676
