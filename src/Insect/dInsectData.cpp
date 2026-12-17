#include "Insect/dInsectData.h"
#include "Bs/dBsInsectFieldMgrExtern.h"

// The tables of the insects (generated from the original by a script; names are ours). The parameters and the spawn
// tables are in the order of item::InsectID.

// 0x00869890
extern const BsInsectFieldMgr::InsectParam g_InsectParams[item::INSECT_ID_NUM] = {
    // 0 INSECT_ID_COMMON_BUTTERFLY
    {2, 0, "Monsirocho", "モンシロチョウ", "Insect/ins_monsiro.bcres", "Insect/m_ins_monsiro.bcres", "",
     0x5580, 0x5680, 0x0, 6.0f, 4.0f, 80, 160, 0, 425, 15.748f, 20, 0xC, 0x0, 2, 33, 1, 0},
    // 1 INSECT_ID_YELLOW_BUTTERFLY
    {2, 1, "Monkicho", "モンキチョウ", "Insect/ins_monki.bcres", "Insect/m_ins_monki.bcres", "",
     0x5580, 0x5680, 0x0, 6.0f, 4.0f, 80, 160, 0, 425, 15.748f, 25, 0xC, 0x0, 2, 33, 1, 0},
    // 2 INSECT_ID_TIGER_BUTTERFLY
    {2, 2, "Agehacho", "アゲハチョウ", "Insect/ins_ageha.bcres", "Insect/m_ins_ageha.bcres", "",
     0x3E80, 0x6280, 0x0, 8.0f, 6.0f, 112, 120, 0, 898, 31.496f, 45, 0xC, 0x0, 6, 33, 1, 0},
    // 3 INSECT_ID_PEACOCK_BUTTERFLY
    {2, 3, "Karasuageha", "カラスアゲハ", "Insect/ins_karasu.bcres", "Insect/m_ins_karasu.bcres", "",
     0x5580, 0x6180, 0x0, 8.0f, 6.0f, 112, 120, 0, 1047, 31.496f, 60, 0xC, 0x0, 6, 33, 1, 0},
    // 4 INSECT_ID_MONARCH_BUTTERFLY
    {2, 4, "Ohkabamadara", "オオカバマダラ", "Insect/ins_ookaba.bcres", "Insect/m_ins_ookaba.bcres", "",
     0x5680, 0x6A80, 0x0, 7.0f, 5.0f, 80, 120, 0, 850, 23.622f, 25, 0xC, 0x0, 4, 33, 1, 0},
    // 5 INSECT_ID_EMPEROR_BUTTERFLY
    {2, 5, "Morufocho", "モルフォチョウ", "Insect/ins_morpho.bcres", "Insect/m_ins_morpho.bcres", "",
     0x4680, 0x6B80, 0x0, 8.0f, 7.0f, 112, 80, 0, 1150, 39.37f, 75, 0xC, 0x0, 3, 38, 1, 0},
    // 6 INSECT_ID_AGRIAS_BUTTERFLY
    {2, 6, "Miirotateha", "ミイロタテハ", "Insect/ins_miiro.bcres", "Insect/m_ins_miiro.bcres", "",
     0x4680, 0x6E80, 0x0, 7.0f, 5.0f, 112, 120, 0, 417, 39.37f, 75, 0xC, 0x0, 3, 33, 1, 0},
    // 7 INSECT_ID_RAJA_B_BUTTERFLY
    {2, 7, "Akaeriageha", "アカエリアゲハ", "Insect/ins_akaeri.bcres", "Insect/m_ins_akaeri.bcres", "",
     0x5800, 0x6580, 0x0, 8.0f, 6.0f, 144, 120, 0, 1402, 141.732f, 75, 0xC, 0x0, 3, 33, 1, 0},
    // 8 INSECT_ID_BIRDWING_BUTTERFLY
    {2, 8, "Arekusandoraageha", "アレクサンドラアゲハ", "Insect/ins_alex.bcres", "Insect/m_ins_alex.bcres", "",
     0x5D80, 0x6D00, 0x0, 12.0f, 8.0f, 192, 80, 0, 1969, 78.74f, 90, 0xC, 0x0, 3, 32, 1, 0},
    // 9 INSECT_ID_MOTH
    {18, 0, "Ga", "ガ", "Insect/ins_ga.bcres", "Insect/m_ins_ga.bcres", "",
     0x3580, 0x5600, 0x0, 7.0f, 5.0f, 80, 400, 0, 433, 23.622f, 5, 0x21, 0x0, 3, 37, 1, 0},
    // 10 INSECT_ID_OAK_SILK_MOTH
    {1, 0, "Yamamayuga", "ヤママユガ", "Insect/ins_ymmga.bcres", "Insect/m_ins_ymmga.bcres", "",
     0x5F00, 0x5700, 0x0, 12.0f, 9.0f, 80, 10, 40, 2520, 78.74f, 85, 0x21, 0x0, 3, 37, 1, 0},
    // 11 INSECT_ID_HONEYBEE
    {12, 0, "Mitubachi", "ミツバチ", "Insect/ins_mitsu.bcres", "Insect/m_ins_mitsu.bcres", "",
     0x4180, 0x4B80, 0x0, 5.0f, 3.0f, 48, 10, 0, 126, 7.874f, 30, 0xC, 0x0, 6, 33, 1, 0},
    // 12 INSECT_ID_BEE
    {13, 0, "Suzumebachi", "スズメバチ", "Insect/ins_suzume.bcres", "Insect/m_ins_suzume.bcres", "",
     0x4700, 0x4F00, 0x0, 15.0f, 15.0f, 0, 0, 0, 236, 15.748f, 70, 0xE, 0x0, 1, 31, 1, 1},
    // 13 INSECT_ID_LONG_LOCUST
    {15, 0, "Shoryobatta", "ショウリョウバッタ", "Insect/ins_syouryou.bcres", "Insect/m_ins_syouryou.bcres", "",
     0x6100, 0x7500, 0x0, 6.0f, 4.0f, 80, 40, 0, 472, 39.37f, 20, 0xC, 0x0, 9, 33, 1, 0},
    // 14 INSECT_ID_MIGRATORY_LOCUST
    {15, 1, "Tonosamabatta", "トノサマバッタ", "Insect/ins_tonosama.bcres", "Insect/m_ins_tonosama.bcres", "",
     0x5E00, 0x6B80, 0x0, 7.0f, 5.0f, 112, 40, 0, 394, 39.37f, 40, 0xC, 0x0, 9, 33, 1, 0},
    // 15 INSECT_ID_RICE_GRASSHOPPER
    {15, 2, "Inago", "イナゴ", "Insect/ins_inago.bcres", "Insect/m_ins_inago.bcres", "",
     0x6100, 0x8180, 0x0, 6.0f, 4.0f, 80, 20, 40, 197, 23.622f, 80, 0x21, 0x0, 9, 33, 1, 0},
    // 16 INSECT_ID_MANTIS
    {9, 0, "Kamakiri", "カマキリ", "Insect/ins_kama.bcres", "Insect/m_ins_kama.bcres", "",
     0x7700, 0x7C00, 0x0, 8.0f, 6.0f, 112, 40, 200, 646, 31.496f, 55, 0xC, 0x0, 7, 33, 1, 0},
    // 17 INSECT_ID_ORCHID_MANTIS
    {9, 1, "Hanakamakiri", "ハナカマキリ", "Insect/ins_hanakama.bcres", "Insect/m_ins_hanakama.bcres", "",
     0x7300, 0x7800, 0x0, 6.0f, 4.0f, 112, 40, 120, 362, 31.496f, 70, 0xC, 0x0, 7, 33, 1, 0},
    // 18 INSECT_ID_BROWN_CICADA
    {4, 0, "Aburazemi", "アブラゼミ", "Insect/ins_abura.bcres", "Insect/m_ins_abura.bcres", "",
     0x4980, 0x7800, 0x0, 7.0f, 4.0f, 112, 40, 200, 449, 11.811f, 5, 0xC, 0x0, 3, 33, 1, 0},
    // 19 INSECT_ID_ROBUST_CICADA
    {4, 1, "Minminzemi", "ミンミンゼミ", "Insect/ins_minmin.bcres", "Insect/m_ins_minmin.bcres", "",
     0x4980, 0x6A80, 0x0, 6.0f, 3.0f, 112, 40, 200, 472, 7.874f, 10, 0xC, 0x0, 3, 33, 1, 0},
    // 20 INSECT_ID_GIANT_CICADA
    {4, 2, "Kumazemi", "クマゼミ", "Insect/ins_kuma.bcres", "Insect/m_ins_kuma.bcres", "",
     0x4980, 0x6F00, 0x0, 7.0f, 4.0f, 112, 40, 200, 488, 7.874f, 20, 0x21, 0x0, 3, 33, 1, 0},
    // 21 INSECT_ID_WALKER_CICADA
    {4, 3, "Tukutukubousi", "ツクツクホウシ", "Insect/ins_tsuku.bcres", "Insect/m_ins_tsuku.bcres", "",
     0x4980, 0x6A80, 0x0, 6.0f, 3.0f, 112, 40, 200, 276, 7.874f, 15, 0xC, 0x0, 3, 33, 1, 0},
    // 22 INSECT_ID_EVENING_CICADA
    {4, 4, "Higurasi", "ヒグラシ", "Insect/ins_higu.bcres", "Insect/m_ins_higu.bcres", "",
     0x4980, 0x7080, 0x0, 6.0f, 3.0f, 112, 40, 200, 260, 11.811f, 20, 0x1A, 0x0, 3, 36, 1, 0},
    // 23 INSECT_ID_CICADA_SHELL
    {3, 0, "Seminonukegara", "セミノヌケガラ", "Insect/ins_seminuke.bcres", "Insect/m_ins_seminuke.bcres", "",
     0x4C00, 0x5B80, 0x0, 7.0f, 4.0f, 0, 0, 0, 315, 7.874f, 5, 0x21, 0x0, 3, 31, 1, 0},
    // 24 INSECT_ID_LANTERN_FLY
    {4, 5, "Biwahagoromo", "ビワハゴロモ", "Insect/ins_biwa.bcres", "Insect/m_ins_biwa.bcres", "",
     0x6780, 0x6C00, 0x0, 8.0f, 5.0f, 112, 40, 80, 551, 23.622f, 70, 0x3F, 0x0, 3, 38, 1, 0},
    // 25 INSECT_ID_RED_DRAGONFLY
    {5, 0, "Akiakane", "アキアカネ", "Insect/ins_akane.bcres", "Insect/m_ins_akane.bcres", "",
     0x5C00, 0x6E00, 0x0, 6.0f, 4.0f, 80, 200, 0, 315, 23.622f, 30, 0x1C, 0x0, 4, 33, 1, 0},
    // 26 INSECT_ID_DARNER_DRAGONFLY
    {5, 1, "Ginyanma", "ギンヤンマ", "Insect/ins_ginyan.bcres", "Insect/m_ins_ginyan.bcres", "",
     0x5F00, 0x7280, 0x0, 7.0f, 5.0f, 80, 200, 0, 606, 15.748f, 40, 0xC, 0x0, 3, 33, 1, 0},
    // 27 INSECT_ID_BANDED_DRAGONFLY
    {5, 2, "Oniyanma", "オニヤンマ", "Insect/ins_oniyan.bcres", "Insect/m_ins_oniyan.bcres", "",
     0x5D80, 0x6E00, 0x0, 9.0f, 7.0f, 80, 120, 0, 827, 23.622f, 65, 0xC, 0x0, 3, 33, 1, 0},
    // 28 INSECT_ID_PETALTAIL_DRAGONFLY
    {5, 3, "Teioumukasiyanma", "テイオウムカシヤンマ", "Insect/ins_mukashi.bcres", "Insect/m_ins_mukashi.bcres", "",
     0x5F00, 0x7480, 0x0, 12.0f, 1e+01f, 112, 80, 0, 1260, 39.37f, 90, 0xC, 0x0, 9, 36, 1, 0},
    // 29 INSECT_ID_ANT
    {0, 0, "Ari", "アリ", "Insect/ins_ari.bcres", "Insect/m_ins_ari.bcres", "",
     0x5380, 0x3D80, 0x0, 0.0f, 8.0f, 0, 0, 0, 47, 4.724f, 5, 0xC, 0x0, 1, 31, 1, 1},
    // 30 INSECT_ID_PONDSKATER
    {28, 0, "Amenbo", "アメンボ", "Insect/ins_amembo.bcres", "Insect/m_ins_amembo.bcres", "",
     0x5A80, 0x5200, 0x0, 0.0f, 6.0f, 0, 0, 0, 118, 7.874f, 25, 0x1C, 0x0, 3, 33, 1, 0},
    // 31 INSECT_ID_DIVING_BEETLE
    {27, 0, "Gengorou", "ゲンゴロウ", "Insect/ins_gengorou.bcres", "Insect/m_ins_gengorou.bcres", "",
     0x4E00, 0x4C80, 0x0, 0.0f, 6.0f, 0, 0, 0, 291, 15.748f, 50, 0x1C, 0x0, 3, 33, 1, 0},
    // 32 INSECT_ID_STINKBUG
    {1, 1, "Kamemusi", "カメムシ", "Insect/ins_kamemushi.bcres", "Insect/m_ins_kamemushi.bcres", "",
     0x5200, 0x5F00, 0x0, 6.0f, 3.0f, 80, 40, 80, 110, 7.874f, 20, 0x21, 0x0, 7, 31, 1, 0},
    // 33 INSECT_ID_SNAIL
    {9, 2, "Katatumuri", "カタツムリ", "Insect/ins_kata.bcres", "Insect/m_ins_kata.bcres", "",
     0x6980, 0x5800, 0x0, 5.0f, 5.0f, 80, 80, 400, 449, 47.244f, 35, 0x1C, 0x0, 7, 31, 1, 0},
    // 34 INSECT_ID_CRICKET
    {15, 3, "Kohrogi", "コオロギ", "Insect/ins_koorogi.bcres", "Insect/m_ins_koorogi.bcres", "",
     0x6D00, 0x7A80, 0x0, 6.0f, 4.0f, 80, 20, 80, 134, 7.874f, 20, 0x33, 0x0, 4, 38, 1, 0},
    // 35 INSECT_ID_BELL_CRICKET
    {15, 4, "Suzumusi", "スズムシ", "Insect/ins_suzu.bcres", "Insect/m_ins_suzu.bcres", "",
     0x6F80, 0x7A00, 0x0, 6.0f, 4.0f, 80, 20, 80, 165, 7.874f, 25, 0x33, 0x0, 4, 38, 1, 0},
    // 36 INSECT_ID_GRASSHOPPER
    {15, 5, "Kirigirisu", "キリギリス", "Insect/ins_kirigiri.bcres", "Insect/m_ins_kirigiri.bcres", "",
     0x6100, 0x7F00, 0x0, 7.0f, 5.0f, 80, 20, 80, 268, 7.874f, 35, 0xC, 0x0, 3, 33, 1, 0},
    // 37 INSECT_ID_MOLE_CRICKET
    {16, 0, "Okera", "オケラ", "Insect/ins_okera.bcres", "Insect/m_ins_okera.bcres", "",
     0x6580, 0x6E00, 0x0, 7.0f, 5.0f, 0, 0, 0, 346, 31.496f, 60, 0x3F, 0x0, 13, 31, 1, 0},
    // 38 INSECT_ID_WALKING_LEAF
    {14, 0, "Konohamusi", "コノハムシ", "Insect/ins_konoha.bcres", "Insect/m_ins_konoha.bcres", "",
     0x8240, 0x5200, 0x0, 9.0f, 7.0f, 48, 10, 0, 591, 15.748f, 50, 0xC, 0x0, 3, 33, 1, 0},
    // 39 INSECT_ID_WALKING_STICK
    {1, 2, "Nanafusi", "ナナフシ", "Insect/ins_nana.bcres", "Insect/m_ins_nana.bcres", "",
     0x5D80, 0x7380, 0x0, 7.0f, 4.0f, 80, 80, 120, 669, 39.37f, 55, 0x1E, 0x0, 9, 33, 1, 0},
    // 40 INSECT_ID_BAGWORM
    {23, 0, "Minomusi", "ミノムシ", "Insect/ins_mino.bcres", "Insect/m_ins_mino.bcres", "",
     0x5800, 0x5000, 0x0, 0.0f, 4.0f, 0, 0, 0, 276, 15.748f, 30, 0x38, 0x0, 11, 31, 1, 0},
    // 41 INSECT_ID_LADYBUG
    {9, 3, "Tentoumusi", "テントウムシ", "Insect/ins_tentou.bcres", "Insect/m_ins_tentou.bcres", "",
     0x6100, 0x4100, 0x0, 6.0f, 4.0f, 80, 200, 0, 51, 3.937f, 30, 0xC, 0x0, 2, 33, 1, 0},
    // 42 INSECT_ID_VIOLIN_BEETLE
    {24, 0, "Baiorinmusi", "バイオリンムシ", "Insect/ins_violin.bcres", "Insect/m_ins_violin.bcres", "",
     0x4E00, 0x6080, 0x0, 6.0f, 3.0f, 80, 120, 0, 402, 39.37f, 55, 0x33, 0x0, 4, 33, 1, 0},
    // 43 INSECT_ID_LONGHORN_BEETLE
    {24, 1, "Kamikirimusi", "カミキリムシ", "Insect/ins_kamikiri.bcres", "Insect/m_ins_kamikiri.bcres", "",
     0x5F00, 0x4C80, 0x0, 6.0f, 3.0f, 80, 120, 0, 409, 15.748f, 60, 0x1E, 0x0, 3, 34, 1, 0},
    // 44 INSECT_ID_TIGER_BEETLE
    {25, 0, "Hanmyou", "ハンミョウ", "Insect/ins_hanmyou.bcres", "Insect/m_ins_hanmyou.bcres", "",
     0x5000, 0x4F00, 0x0, 6.0f, 4.0f, 64, 10, 400, 142, 6.299f, 70, 0x21, 0x0, 6, 33, 1, 0},
    // 45 INSECT_ID_DUNG_BEETLE
    {26, 0, "Funkorogasi", "フンコロガシ", "Insect/ins_hunkoro.bcres", "Insect/m_ins_hunkoro.bcres", "Insect/m_ins_ball.bcres",
     0x5E80, 0x5980, 0x3380, 6.0f, 8.0f, 112, 200, 0, 260, 15.748f, 70, 0x23, 0x0, 5, 38, 1, 0},
    // 46 INSECT_ID_WHARF_ROACH
    {21, 0, "Funamusi", "フナムシ", "Insect/ins_funamushi.bcres", "Insect/m_ins_funamushi.bcres", "",
     0x3780, 0x5200, 0x0, 6.0f, 4.0f, 112, 40, 400, 331, 15.748f, 20, 0x21, 0x0, 1, 31, 1, 0},
    // 47 INSECT_ID_HERMIT_CRAB
    {11, 0, "Yadokari", "ヤドカリ", "Insect/ins_yadokari.bcres", "Insect/m_ins_yadokari.bcres", "",
     0x6B40, 0x8900, 0x0, 8.0f, 6.0f, 80, 10, 0, 315, 15.748f, 50, 0x21, 0x0, 3, 38, 1, 0},
    // 48 INSECT_ID_FIREFLY
    {7, 0, "Hotaru", "ホタル", "", "Insect/m_ins_hotaru.bcres", "",
     0x0, 0x8000, 0x0, 6.0f, 4.0f, 80, 80, 0, 102, 7.874f, 50, 0x21, 0x0, 3, 37, 1, 0},
    // 49 INSECT_ID_FRUIT_BEETLE
    {1, 3, "Koganemusi", "コガネムシ", "Insect/ins_kogane.bcres", "Insect/m_ins_kogane.bcres", "",
     0x5F80, 0x6980, 0x0, 6.0f, 3.0f, 80, 40, 80, 157, 11.811f, 30, 0x33, 0x0, 3, 31, 1, 0},
    // 50 INSECT_ID_SCARAB_BEETLE
    {1, 4, "Platinumkogane", "プラチナコガネ", "Insect/ins_plakoga.bcres", "Insect/m_ins_plakoga.bcres", "",
     0x6080, 0x6500, 0x0, 6.0f, 3.0f, 112, 10, 40, 252, 11.811f, 85, 0x3, 0x0, 3, 38, 1, 0},
    // 51 INSECT_ID_JEWEL_BEETLE
    {1, 5, "Tamamusi", "タマムシ", "Insect/ins_tama.bcres", "Insect/m_ins_tama.bcres", "",
     0x6100, 0x5280, 0x0, 6.0f, 3.0f, 80, 40, 80, 276, 15.748f, 60, 0xC, 0x0, 3, 33, 1, 0},
    // 52 INSECT_ID_MIYAMA_STAG
    {1, 6, "Miyamakuwagata", "ミヤマクワガタ", "Insect/ins_miyakwa.bcres", "Insect/m_ins_miyakwa.bcres", "",
     0x5080, 0x5900, 0x0, 7.5f, 5.0f, 80, 10, 40, 472, 31.496f, 60, 0x23, 0x0, 3, 31, 1, 0},
    // 53 INSECT_ID_SAW_STAG
    {1, 7, "Nokogirikuwagata", "ノコギリクワガタ", "Insect/ins_nokokwa.bcres", "Insect/m_ins_nokokwa.bcres", "",
     0x5080, 0x5900, 0x0, 7.5f, 5.0f, 80, 10, 40, 425, 47.244f, 70, 0x23, 0x0, 3, 31, 1, 0},
    // 54 INSECT_ID_GIANT_STAG
    {1, 8, "Ohkuwagata", "オオクワガタ", "Insect/ins_ookwa.bcres", "Insect/m_ins_ookwa.bcres", "",
     0x5180, 0x5900, 0x0, 8.5f, 5.0f, 112, 10, 40, 433, 39.37f, 80, 0x23, 0x0, 3, 38, 1, 0},
    // 55 INSECT_ID_RAINBOW_STAG
    {1, 9, "Nijiirokuwagata", "ニジイロクワガタ", "Insect/ins_nijikwa.bcres", "Insect/m_ins_nijikwa.bcres", "",
     0x5080, 0x5A00, 0x0, 6.0f, 4.0f, 80, 10, 40, 472, 23.622f, 85, 0x23, 0x0, 3, 38, 1, 0},
    // 56 INSECT_ID_CYCLOMMATUS_STAG
    {1, 10, "Hosoakakuwagata", "ホソアカクワガタ", "Insect/ins_hosokwa.bcres", "Insect/m_ins_hosokwa.bcres", "",
     0x5080, 0x5800, 0x0, 7.5f, 5.0f, 80, 10, 40, 709, 31.496f, 90, 0x23, 0x0, 3, 38, 1, 0},
    // 57 INSECT_ID_GOLDEN_STAG
    {1, 11, "Ougononikuwagata", "オウゴンオニクワガタ", "Insect/ins_ougon.bcres", "Insect/m_ins_ougon.bcres", "",
     0x5080, 0x7100, 0x0, 7.0f, 4.0f, 144, 10, 40, 488, 15.748f, 100, 0x23, 0x0, 3, 38, 1, 0},
    // 58 INSECT_ID_HORNED_DYNASTID
    {1, 12, "Kabutomusi", "カブトムシ", "Insect/ins_kbt.bcres", "Insect/m_ins_kbt.bcres", "",
     0x5E80, 0x5B00, 0x0, 7.0f, 4.0f, 80, 10, 40, 567, 23.622f, 65, 0x23, 0x0, 3, 38, 1, 0},
    // 59 INSECT_ID_HORNED_ATLAS
    {1, 13, "Kohkasasuohkabuto", "コーカサスオオカブト", "Insect/ins_kokbt.bcres", "Insect/m_ins_kokbt.bcres", "",
     0x5280, 0x5B80, 0x0, 8.5f, 5.0f, 112, 10, 40, 1197, 62.992f, 85, 0x23, 0x0, 3, 38, 1, 0},
    // 60 INSECT_ID_HORNED_ELEPHANT
    {1, 14, "Zoukabuto", "ゾウカブト", "Insect/ins_zokbt.bcres", "Insect/m_ins_zokbt.bcres", "",
     0x5E80, 0x5900, 0x0, 9.0f, 5.0f, 112, 10, 40, 1150, 62.992f, 80, 0x23, 0x0, 3, 38, 1, 0},
    // 61 INSECT_ID_HORNED_HERCULES
    {1, 15, "Herakuresuohkabuto", "ヘラクレスオオカブト", "Insect/ins_helkbt.bcres", "Insect/m_ins_helkbt.bcres", "",
     0x5380, 0x7980, 0x0, 9.0f, 5.0f, 144, 10, 40, 1260, 62.992f, 100, 0x23, 0x0, 3, 38, 1, 0},
    // 62 INSECT_ID_GOLIATH_BEETLE
    {1, 16, "Goraiasuhanamuguri", "ゴライアスハナムグリ", "Insect/ins_gorias.bcres", "Insect/m_ins_gorias.bcres", "",
     0x4F80, 0x5A80, 0x0, 9.0f, 5.0f, 80, 10, 40, 850, 47.244f, 90, 0x23, 0x0, 3, 38, 1, 0},
    // 63 INSECT_ID_FLEA
    {8, 0, "Nomi", "ノミ", "Insect/ins_nomi.bcres", "Insect/m_ins_nomi.bcres", "",
     0x2A00, 0x3280, 0x0, 0.0f, 3.0f, 0, 0, 0, 24, 2.362f, 5, 0x3F, 0x0, 7, 31, 1, 0},
    // 64 INSECT_ID_PILL_BUG
    {19, 0, "Dangomusi", "ダンゴムシ", "Insect/ins_dango.bcres", "Insect/m_ins_dango.bcres", "",
     0x5800, 0x4500, 0x0, 4.0f, 4.0f, 80, 80, 0, 102, 7.874f, 5, 0x3F, 0x0, 1, 31, 1, 0},
    // 65 INSECT_ID_MOSQUITO
    {17, 0, "Ka", "カ", "Insect/ins_ka.bcres", "Insect/m_ins_ka.bcres", "",
     0x2880, 0x4580, 0x0, 3.0f, 3.0f, 0, 0, 0, 35, 3.937f, 5, 0x3F, 0x0, 3, 37, 1, 0},
    // 66 INSECT_ID_FLY
    {10, 0, "Hae", "ハエ", "Insect/ins_hae.bcres", "Insect/m_ins_hae.bcres", "",
     0x3100, 0x4180, 0x0, 3.0f, 3.0f, 48, 120, 0, 71, 7.874f, 10, 0x3F, 0x0, 1, 31, 1, 0},
    // 67 INSECT_ID_HOUSE_CENTIPEDE
    {19, 1, "Geji", "ゲジ", "Insect/ins_geji.bcres", "Insect/m_ins_geji.bcres", "",
     0x4200, 0x6F80, 0x0, 8.0f, 6.0f, 0, 0, 0, 197, 15.748f, 30, 0x21, 0x0, 9, 38, 1, 0},
    // 68 INSECT_ID_CENTIPEDE
    {19, 2, "Mukade", "ムカデ", "Insect/ins_mukade.bcres", "Insect/m_ins_mukade.bcres", "",
     0x4180, 0x6780, 0x0, 4.0f, 6.0f, 0, 0, 0, 1197, 118.11f, 65, 0x3F, 0x0, 10, 37, 1, 0},
    // 69 INSECT_ID_SPIDER
    {23, 1, "Kumo", "クモ", "Insect/ins_kumo.bcres", "Insect/m_ins_kumo.bcres", "",
     0x6B80, 0x6380, 0x0, 0.0f, 4.0f, 0, 0, 0, 197, 15.748f, 50, 0x3F, 0x0, 7, 31, 1, 0},
    // 70 INSECT_ID_TARANTULA
    {20, 0, "Taranchura", "タランチュラ", "Insect/ins_taran.bcres", "Insect/m_ins_taran.bcres", "",
     0x6680, 0x7300, 0x0, 9.0f, 7.0f, 120, 10, 120, 654, 62.992f, 75, 0x21, 0x0, 3, 37, 1, 0},
    // 71 INSECT_ID_SCORPION
    {20, 1, "Sasori", "サソリ", "Insect/ins_sasori.bcres", "Insect/m_ins_sasori.bcres", "",
     0x6F00, 0x7780, 0x0, 1e+01f, 8.0f, 120, 10, 120, 1598, 62.992f, 80, 0x21, 0x0, 3, 37, 1, 0},
    // 72 INSECT_ID_SNOWFLAKE
    {22, 0, "Snowcrystal", "雪の結晶", "Insect/etc_snow.bcres", "Insect/m_etc_snow.bcres", "",
     0x5200, 0x4180, 0x0, 7.0f, 5.0f, 48, 10, 0, 31, 3.937f, 5, 0x0, 0x0, 0, 0, 0, 0},
    // 73 INSECT_ID_RED_FEATHER
    {6, 0, "FeatherRed", "あかいはね", "Insect/etc_feather.bcres", "Insect/m_etc_feather.bcres", "",
     0x8000, 0x6F00, 0x0, 7.0f, 5.0f, 48, 10, 0, 157, 7.874f, 5, 0x0, 0x0, 0, 0, 0, 0},
    // 74 INSECT_ID_BLUE_FEATHER
    {6, 1, "FeatherBlue", "あおいはね", "Insect/etc_feather.bcres", "Insect/m_etc_feather.bcres", "",
     0x8000, 0x6F00, 0x0, 7.0f, 5.0f, 48, 10, 0, 157, 7.874f, 5, 0x0, 0x0, 0, 0, 0, 0},
    // 75 INSECT_ID_GREEN_FEATHER
    {6, 2, "FeatherGreen", "みどりのはね", "Insect/etc_feather.bcres", "Insect/m_etc_feather.bcres", "",
     0x8000, 0x6F00, 0x0, 7.0f, 5.0f, 48, 10, 0, 157, 7.874f, 5, 0x0, 0x0, 0, 0, 0, 0},
    // 76 INSECT_ID_YELLOW_FEATHER
    {6, 3, "FeatherYellow", "きいろいはね", "Insect/etc_feather.bcres", "Insect/m_etc_feather.bcres", "",
     0x8000, 0x6F00, 0x0, 7.0f, 5.0f, 48, 10, 0, 157, 7.874f, 5, 0x0, 0x0, 0, 0, 0, 0},
    // 77 INSECT_ID_PURPLE_FEATHER
    {6, 4, "FeatherPurple", "むらさきのはね", "Insect/etc_feather.bcres", "Insect/m_etc_feather.bcres", "",
     0x8000, 0x6F00, 0x0, 7.0f, 5.0f, 48, 10, 0, 157, 7.874f, 5, 0x0, 0x0, 0, 0, 0, 0},
    // 78 INSECT_ID_WHITE_FEATHER
    {6, 5, "FeatherWhite", "しろいはね", "Insect/etc_feather.bcres", "Insect/m_etc_feather.bcres", "",
     0x8000, 0x6F00, 0x0, 7.0f, 5.0f, 48, 10, 0, 157, 7.874f, 5, 0x0, 0x0, 0, 0, 0, 0},
    // 79 INSECT_ID_PINK_FEATHER
    {6, 6, "FeatherPink", "ぴんくのはね", "Insect/etc_feather.bcres", "Insect/m_etc_feather.bcres", "",
     0x8000, 0x6F00, 0x0, 7.0f, 5.0f, 48, 10, 0, 157, 7.874f, 5, 0x0, 0x0, 0, 0, 0, 0},
    // 80 INSECT_ID_RAINBOW_FEATHER
    {6, 7, "FeatherRainbow", "にじいろのはね", "Insect/etc_feather.bcres", "Insect/m_etc_feather.bcres", "",
     0x8000, 0x6F00, 0x0, 7.0f, 5.0f, 48, 10, 0, 157, 7.874f, 5, 0x0, 0x0, 0, 0, 0, 0},
    // 81 INSECT_ID_GOOD_LUCK_CHARM
    {22, 1, "Amulet", "おまもり", "Insect/etc_snow.bcres", "Insect/m_etc_charm.bcres", "",
     0x5200, 0x5380, 0x0, 7.0f, 5.0f, 48, 10, 0, 31, 3.937f, 5, 0x0, 0x0, 0, 0, 0, 0},
    // 82 INSECT_ID_UNKNOWN_82
    {22, 2, "InsectDummy", "ムシダミー", "Insect/etc_snow.bcres", "Insect/m_etc_snow.bcres", "",
     0x5200, 0x4180, 0x0, 7.0f, 5.0f, 48, 10, 0, 31, 3.937f, 5, 0x0, 0x0, 0, 0, 0, 0},
};

// 0x0086D304
extern const BsInsectFieldMgr::SpawnEntry g_TownInsectSpawnTables[12][INSECT_PERIOD_NUM][33] = {
    {
        // 0, period 0
        {
            {item::INSECT_ID_MOLE_CRICKET, 30}, {item::INSECT_ID_BAGWORM, 80}, {item::INSECT_ID_DUNG_BEETLE, 100},
            {item::INSECT_ID_WHARF_ROACH, 105}, {item::INSECT_ID_PILL_BUG, 255}, {item::INSECT_ID_SNOWFLAKE, 305},
            {item::INSECT_ID_NUM, 1000},
        },
        // 0, period 1
        {
            {item::INSECT_ID_MOLE_CRICKET, 30}, {item::INSECT_ID_BAGWORM, 80}, {item::INSECT_ID_DUNG_BEETLE, 100},
            {item::INSECT_ID_WHARF_ROACH, 105}, {item::INSECT_ID_PILL_BUG, 255}, {item::INSECT_ID_SNOWFLAKE, 305},
            {item::INSECT_ID_NUM, 1000},
        },
        // 0, period 2
        {
            {item::INSECT_ID_MOLE_CRICKET, 30}, {item::INSECT_ID_BAGWORM, 80}, {item::INSECT_ID_WHARF_ROACH, 85},
            {item::INSECT_ID_PILL_BUG, 235}, {item::INSECT_ID_SNOWFLAKE, 285}, {item::INSECT_ID_NUM, 1000},
        },
        // 0, period 3
        {
            {item::INSECT_ID_MOLE_CRICKET, 30}, {item::INSECT_ID_BAGWORM, 80}, {item::INSECT_ID_WHARF_ROACH, 85},
            {item::INSECT_ID_PILL_BUG, 235}, {item::INSECT_ID_CENTIPEDE, 285}, {item::INSECT_ID_SNOWFLAKE, 335},
            {item::INSECT_ID_NUM, 1000},
        },
        // 0, period 4
        {
            {item::INSECT_ID_MOLE_CRICKET, 30}, {item::INSECT_ID_BAGWORM, 80}, {item::INSECT_ID_DUNG_BEETLE, 90},
            {item::INSECT_ID_WHARF_ROACH, 95}, {item::INSECT_ID_PILL_BUG, 245}, {item::INSECT_ID_CENTIPEDE, 295},
            {item::INSECT_ID_SNOWFLAKE, 345}, {item::INSECT_ID_NUM, 1000},
        },
        // 0, period 5
        {
            {item::INSECT_ID_MOLE_CRICKET, 30}, {item::INSECT_ID_BAGWORM, 80}, {item::INSECT_ID_DUNG_BEETLE, 90},
            {item::INSECT_ID_WHARF_ROACH, 95}, {item::INSECT_ID_PILL_BUG, 245}, {item::INSECT_ID_CENTIPEDE, 295},
            {item::INSECT_ID_SNOWFLAKE, 345}, {item::INSECT_ID_NUM, 1000},
        },
    },
    {
        // 1, period 0
        {
            {item::INSECT_ID_MOLE_CRICKET, 30}, {item::INSECT_ID_BAGWORM, 80}, {item::INSECT_ID_DUNG_BEETLE, 100},
            {item::INSECT_ID_WHARF_ROACH, 105}, {item::INSECT_ID_PILL_BUG, 255}, {item::INSECT_ID_SNOWFLAKE, 305},
            {item::INSECT_ID_NUM, 1000},
        },
        // 1, period 1
        {
            {item::INSECT_ID_MOLE_CRICKET, 30}, {item::INSECT_ID_BAGWORM, 80}, {item::INSECT_ID_DUNG_BEETLE, 100},
            {item::INSECT_ID_WHARF_ROACH, 105}, {item::INSECT_ID_PILL_BUG, 255}, {item::INSECT_ID_SNOWFLAKE, 305},
            {item::INSECT_ID_NUM, 1000},
        },
        // 1, period 2
        {
            {item::INSECT_ID_MOLE_CRICKET, 30}, {item::INSECT_ID_BAGWORM, 80}, {item::INSECT_ID_WHARF_ROACH, 85},
            {item::INSECT_ID_PILL_BUG, 235}, {item::INSECT_ID_SNOWFLAKE, 285}, {item::INSECT_ID_NUM, 1000},
        },
        // 1, period 3
        {
            {item::INSECT_ID_MOLE_CRICKET, 30}, {item::INSECT_ID_BAGWORM, 80}, {item::INSECT_ID_WHARF_ROACH, 85},
            {item::INSECT_ID_PILL_BUG, 235}, {item::INSECT_ID_CENTIPEDE, 285}, {item::INSECT_ID_SNOWFLAKE, 335},
            {item::INSECT_ID_NUM, 1000},
        },
        // 1, period 4
        {
            {item::INSECT_ID_MOLE_CRICKET, 30}, {item::INSECT_ID_BAGWORM, 80}, {item::INSECT_ID_DUNG_BEETLE, 90},
            {item::INSECT_ID_WHARF_ROACH, 95}, {item::INSECT_ID_PILL_BUG, 245}, {item::INSECT_ID_CENTIPEDE, 295},
            {item::INSECT_ID_SNOWFLAKE, 345}, {item::INSECT_ID_NUM, 1000},
        },
        // 1, period 5
        {
            {item::INSECT_ID_MOLE_CRICKET, 30}, {item::INSECT_ID_BAGWORM, 80}, {item::INSECT_ID_DUNG_BEETLE, 90},
            {item::INSECT_ID_WHARF_ROACH, 95}, {item::INSECT_ID_PILL_BUG, 245}, {item::INSECT_ID_CENTIPEDE, 295},
            {item::INSECT_ID_SNOWFLAKE, 345}, {item::INSECT_ID_NUM, 1000},
        },
    },
    {
        // 2, period 0
        {
            {item::INSECT_ID_MOLE_CRICKET, 30}, {item::INSECT_ID_WHARF_ROACH, 35}, {item::INSECT_ID_FLEA, 40},
            {item::INSECT_ID_PILL_BUG, 190}, {item::INSECT_ID_SPIDER, 240}, {item::INSECT_ID_NUM, 1000},
        },
        // 2, period 1
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 40}, {item::INSECT_ID_YELLOW_BUTTERFLY, 80},
            {item::INSECT_ID_TIGER_BUTTERFLY, 100}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 120},
            {item::INSECT_ID_MOLE_CRICKET, 150}, {item::INSECT_ID_WHARF_ROACH, 155}, {item::INSECT_ID_FLEA, 160},
            {item::INSECT_ID_PILL_BUG, 310}, {item::INSECT_ID_SPIDER, 360}, {item::INSECT_ID_NUM, 1000},
        },
        // 2, period 2
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 120}, {item::INSECT_ID_YELLOW_BUTTERFLY, 240},
            {item::INSECT_ID_TIGER_BUTTERFLY, 300}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 350},
            {item::INSECT_ID_HONEYBEE, 450}, {item::INSECT_ID_MOLE_CRICKET, 480}, {item::INSECT_ID_LADYBUG, 600},
            {item::INSECT_ID_TIGER_BEETLE, 605}, {item::INSECT_ID_WHARF_ROACH, 610}, {item::INSECT_ID_FLEA, 615},
            {item::INSECT_ID_PILL_BUG, 765}, {item::INSECT_ID_SPIDER, 815}, {item::INSECT_ID_NUM, 1000},
        },
        // 2, period 3
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 120}, {item::INSECT_ID_YELLOW_BUTTERFLY, 240},
            {item::INSECT_ID_TIGER_BUTTERFLY, 300}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 350},
            {item::INSECT_ID_HONEYBEE, 410}, {item::INSECT_ID_MOLE_CRICKET, 440}, {item::INSECT_ID_LADYBUG, 520},
            {item::INSECT_ID_TIGER_BEETLE, 525}, {item::INSECT_ID_WHARF_ROACH, 530}, {item::INSECT_ID_FLEA, 535},
            {item::INSECT_ID_PILL_BUG, 685}, {item::INSECT_ID_SPIDER, 735}, {item::INSECT_ID_NUM, 1000},
        },
        // 2, period 4
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 40}, {item::INSECT_ID_YELLOW_BUTTERFLY, 80},
            {item::INSECT_ID_TIGER_BUTTERFLY, 100}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 120},
            {item::INSECT_ID_MOLE_CRICKET, 150}, {item::INSECT_ID_TIGER_BEETLE, 155},
            {item::INSECT_ID_WHARF_ROACH, 160}, {item::INSECT_ID_FLEA, 165}, {item::INSECT_ID_PILL_BUG, 315},
            {item::INSECT_ID_SPIDER, 365}, {item::INSECT_ID_NUM, 1000},
        },
        // 2, period 5
        {
            {item::INSECT_ID_MOLE_CRICKET, 30}, {item::INSECT_ID_WHARF_ROACH, 35}, {item::INSECT_ID_FLEA, 40},
            {item::INSECT_ID_PILL_BUG, 190}, {item::INSECT_ID_SPIDER, 240}, {item::INSECT_ID_NUM, 1000},
        },
    },
    {
        // 3, period 0
        {
            {item::INSECT_ID_STINKBUG, 10}, {item::INSECT_ID_SNAIL, 50}, {item::INSECT_ID_MOLE_CRICKET, 80},
            {item::INSECT_ID_WHARF_ROACH, 85}, {item::INSECT_ID_FLEA, 90}, {item::INSECT_ID_PILL_BUG, 180},
            {item::INSECT_ID_SPIDER, 270}, {item::INSECT_ID_NUM, 1000},
        },
        // 3, period 1
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 50}, {item::INSECT_ID_YELLOW_BUTTERFLY, 100},
            {item::INSECT_ID_TIGER_BUTTERFLY, 130}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 160},
            {item::INSECT_ID_STINKBUG, 170}, {item::INSECT_ID_SNAIL, 210}, {item::INSECT_ID_MOLE_CRICKET, 240},
            {item::INSECT_ID_WHARF_ROACH, 245}, {item::INSECT_ID_FLEA, 250}, {item::INSECT_ID_PILL_BUG, 340},
            {item::INSECT_ID_SPIDER, 430}, {item::INSECT_ID_NUM, 1000},
        },
        // 3, period 2
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 200}, {item::INSECT_ID_YELLOW_BUTTERFLY, 400},
            {item::INSECT_ID_TIGER_BUTTERFLY, 480}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 530},
            {item::INSECT_ID_HONEYBEE, 650}, {item::INSECT_ID_MANTIS, 700}, {item::INSECT_ID_ORCHID_MANTIS, 710},
            {item::INSECT_ID_STINKBUG, 720}, {item::INSECT_ID_SNAIL, 750}, {item::INSECT_ID_MOLE_CRICKET, 780},
            {item::INSECT_ID_LADYBUG, 900}, {item::INSECT_ID_TIGER_BEETLE, 905}, {item::INSECT_ID_WHARF_ROACH, 910},
            {item::INSECT_ID_FLEA, 915}, {item::INSECT_ID_PILL_BUG, 925}, {item::INSECT_ID_SPIDER, 975},
            {item::INSECT_ID_NUM, 1000},
        },
        // 3, period 3
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 200}, {item::INSECT_ID_YELLOW_BUTTERFLY, 400},
            {item::INSECT_ID_TIGER_BUTTERFLY, 480}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 530},
            {item::INSECT_ID_HONEYBEE, 610}, {item::INSECT_ID_MANTIS, 660}, {item::INSECT_ID_ORCHID_MANTIS, 670},
            {item::INSECT_ID_STINKBUG, 680}, {item::INSECT_ID_SNAIL, 710}, {item::INSECT_ID_MOLE_CRICKET, 740},
            {item::INSECT_ID_LADYBUG, 830}, {item::INSECT_ID_TIGER_BEETLE, 835}, {item::INSECT_ID_WHARF_ROACH, 840},
            {item::INSECT_ID_FLEA, 845}, {item::INSECT_ID_PILL_BUG, 915}, {item::INSECT_ID_SPIDER, 995},
            {item::INSECT_ID_NUM, 1000},
        },
        // 3, period 4
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 50}, {item::INSECT_ID_YELLOW_BUTTERFLY, 100},
            {item::INSECT_ID_TIGER_BUTTERFLY, 130}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 160},
            {item::INSECT_ID_STINKBUG, 170}, {item::INSECT_ID_SNAIL, 210}, {item::INSECT_ID_MOLE_CRICKET, 240},
            {item::INSECT_ID_TIGER_BEETLE, 245}, {item::INSECT_ID_WHARF_ROACH, 250}, {item::INSECT_ID_FLEA, 255},
            {item::INSECT_ID_PILL_BUG, 345}, {item::INSECT_ID_SPIDER, 435}, {item::INSECT_ID_NUM, 1000},
        },
        // 3, period 5
        {
            {item::INSECT_ID_STINKBUG, 10}, {item::INSECT_ID_SNAIL, 50}, {item::INSECT_ID_MOLE_CRICKET, 80},
            {item::INSECT_ID_WHARF_ROACH, 85}, {item::INSECT_ID_FLEA, 90}, {item::INSECT_ID_PILL_BUG, 180},
            {item::INSECT_ID_SPIDER, 270}, {item::INSECT_ID_NUM, 1000},
        },
    },
    {
        // 4, period 0
        {
            {item::INSECT_ID_MOTH, 50}, {item::INSECT_ID_STINKBUG, 60}, {item::INSECT_ID_SNAIL, 120},
            {item::INSECT_ID_MOLE_CRICKET, 150}, {item::INSECT_ID_WHARF_ROACH, 155}, {item::INSECT_ID_FLEA, 160},
            {item::INSECT_ID_PILL_BUG, 250}, {item::INSECT_ID_SPIDER, 340}, {item::INSECT_ID_NUM, 1000},
        },
        // 4, period 1
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 50}, {item::INSECT_ID_YELLOW_BUTTERFLY, 100},
            {item::INSECT_ID_TIGER_BUTTERFLY, 130}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 160},
            {item::INSECT_ID_STINKBUG, 170}, {item::INSECT_ID_SNAIL, 230}, {item::INSECT_ID_MOLE_CRICKET, 260},
            {item::INSECT_ID_WHARF_ROACH, 265}, {item::INSECT_ID_FLEA, 270}, {item::INSECT_ID_PILL_BUG, 360},
            {item::INSECT_ID_SPIDER, 450}, {item::INSECT_ID_NUM, 1000},
        },
        // 4, period 2
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 180}, {item::INSECT_ID_YELLOW_BUTTERFLY, 360},
            {item::INSECT_ID_TIGER_BUTTERFLY, 480}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 560},
            {item::INSECT_ID_RAJA_B_BUTTERFLY, 570}, {item::INSECT_ID_HONEYBEE, 670},
            {item::INSECT_ID_LONG_LOCUST, 690}, {item::INSECT_ID_MANTIS, 740}, {item::INSECT_ID_ORCHID_MANTIS, 750},
            {item::INSECT_ID_PONDSKATER, 770}, {item::INSECT_ID_DIVING_BEETLE, 780}, {item::INSECT_ID_STINKBUG, 790},
            {item::INSECT_ID_SNAIL, 830}, {item::INSECT_ID_MOLE_CRICKET, 850}, {item::INSECT_ID_LADYBUG, 940},
            {item::INSECT_ID_TIGER_BEETLE, 945}, {item::INSECT_ID_WHARF_ROACH, 950}, {item::INSECT_ID_FLEA, 955},
            {item::INSECT_ID_PILL_BUG, 965}, {item::INSECT_ID_SPIDER, 995}, {item::INSECT_ID_NUM, 1000},
        },
        // 4, period 3
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 180}, {item::INSECT_ID_YELLOW_BUTTERFLY, 330},
            {item::INSECT_ID_TIGER_BUTTERFLY, 430}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 490},
            {item::INSECT_ID_RAJA_B_BUTTERFLY, 500}, {item::INSECT_ID_HONEYBEE, 600},
            {item::INSECT_ID_LONG_LOCUST, 620}, {item::INSECT_ID_MANTIS, 670}, {item::INSECT_ID_ORCHID_MANTIS, 680},
            {item::INSECT_ID_PONDSKATER, 700}, {item::INSECT_ID_DIVING_BEETLE, 710}, {item::INSECT_ID_STINKBUG, 720},
            {item::INSECT_ID_SNAIL, 780}, {item::INSECT_ID_MOLE_CRICKET, 800}, {item::INSECT_ID_LADYBUG, 900},
            {item::INSECT_ID_TIGER_BEETLE, 905}, {item::INSECT_ID_WHARF_ROACH, 910}, {item::INSECT_ID_FLEA, 915},
            {item::INSECT_ID_PILL_BUG, 925}, {item::INSECT_ID_SPIDER, 995}, {item::INSECT_ID_NUM, 1000},
        },
        // 4, period 4
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 50}, {item::INSECT_ID_YELLOW_BUTTERFLY, 100},
            {item::INSECT_ID_TIGER_BUTTERFLY, 130}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 160},
            {item::INSECT_ID_LONG_LOCUST, 210}, {item::INSECT_ID_STINKBUG, 220}, {item::INSECT_ID_SNAIL, 280},
            {item::INSECT_ID_MOLE_CRICKET, 310}, {item::INSECT_ID_TIGER_BEETLE, 315},
            {item::INSECT_ID_WHARF_ROACH, 320}, {item::INSECT_ID_FLEA, 325}, {item::INSECT_ID_PILL_BUG, 415},
            {item::INSECT_ID_SPIDER, 505}, {item::INSECT_ID_NUM, 1000},
        },
        // 4, period 5
        {
            {item::INSECT_ID_MOTH, 30}, {item::INSECT_ID_STINKBUG, 40}, {item::INSECT_ID_SNAIL, 100},
            {item::INSECT_ID_MOLE_CRICKET, 130}, {item::INSECT_ID_WHARF_ROACH, 135}, {item::INSECT_ID_FLEA, 140},
            {item::INSECT_ID_PILL_BUG, 230}, {item::INSECT_ID_SPIDER, 320}, {item::INSECT_ID_NUM, 1000},
        },
    },
    {
        // 5, period 0
        {
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 10}, {item::INSECT_ID_MOTH, 170}, {item::INSECT_ID_OAK_SILK_MOTH, 190},
            {item::INSECT_ID_LANTERN_FLY, 220}, {item::INSECT_ID_STINKBUG, 230}, {item::INSECT_ID_SNAIL, 270},
            {item::INSECT_ID_WHARF_ROACH, 280}, {item::INSECT_ID_FIREFLY, 780}, {item::INSECT_ID_RAINBOW_STAG, 790},
            {item::INSECT_ID_GOLIATH_BEETLE, 800}, {item::INSECT_ID_FLEA, 810}, {item::INSECT_ID_PILL_BUG, 860},
            {item::INSECT_ID_MOSQUITO, 900}, {item::INSECT_ID_SPIDER, 950}, {item::INSECT_ID_TARANTULA, 955},
            {item::INSECT_ID_NUM, 1000},
        },
        // 5, period 1
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 50}, {item::INSECT_ID_YELLOW_BUTTERFLY, 100},
            {item::INSECT_ID_TIGER_BUTTERFLY, 130}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 160},
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 170}, {item::INSECT_ID_LANTERN_FLY, 200},
            {item::INSECT_ID_STINKBUG, 210}, {item::INSECT_ID_SNAIL, 360}, {item::INSECT_ID_VIOLIN_BEETLE, 400},
            {item::INSECT_ID_WHARF_ROACH, 410}, {item::INSECT_ID_RAINBOW_STAG, 420},
            {item::INSECT_ID_GOLIATH_BEETLE, 430}, {item::INSECT_ID_FLEA, 440}, {item::INSECT_ID_PILL_BUG, 530},
            {item::INSECT_ID_SPIDER, 620}, {item::INSECT_ID_NUM, 1000},
        },
        // 5, period 2
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 140}, {item::INSECT_ID_YELLOW_BUTTERFLY, 270},
            {item::INSECT_ID_TIGER_BUTTERFLY, 390}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 480},
            {item::INSECT_ID_AGRIAS_BUTTERFLY, 490}, {item::INSECT_ID_RAJA_B_BUTTERFLY, 500},
            {item::INSECT_ID_BIRDWING_BUTTERFLY, 505}, {item::INSECT_ID_HONEYBEE, 605},
            {item::INSECT_ID_LONG_LOCUST, 625}, {item::INSECT_ID_MANTIS, 645}, {item::INSECT_ID_ORCHID_MANTIS, 655},
            {item::INSECT_ID_DARNER_DRAGONFLY, 715}, {item::INSECT_ID_PONDSKATER, 755},
            {item::INSECT_ID_DIVING_BEETLE, 775}, {item::INSECT_ID_STINKBUG, 785}, {item::INSECT_ID_SNAIL, 860},
            {item::INSECT_ID_LADYBUG, 900}, {item::INSECT_ID_VIOLIN_BEETLE, 940}, {item::INSECT_ID_TIGER_BEETLE, 945},
            {item::INSECT_ID_WHARF_ROACH, 955}, {item::INSECT_ID_FLEA, 965}, {item::INSECT_ID_PILL_BUG, 975},
            {item::INSECT_ID_SPIDER, 995}, {item::INSECT_ID_NUM, 1000},
        },
        // 5, period 3
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 140}, {item::INSECT_ID_YELLOW_BUTTERFLY, 270},
            {item::INSECT_ID_TIGER_BUTTERFLY, 370}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 450},
            {item::INSECT_ID_AGRIAS_BUTTERFLY, 460}, {item::INSECT_ID_RAJA_B_BUTTERFLY, 470},
            {item::INSECT_ID_HONEYBEE, 540}, {item::INSECT_ID_LONG_LOCUST, 560}, {item::INSECT_ID_MANTIS, 580},
            {item::INSECT_ID_ORCHID_MANTIS, 590}, {item::INSECT_ID_LANTERN_FLY, 600},
            {item::INSECT_ID_DARNER_DRAGONFLY, 710}, {item::INSECT_ID_PONDSKATER, 750},
            {item::INSECT_ID_DIVING_BEETLE, 770}, {item::INSECT_ID_STINKBUG, 780}, {item::INSECT_ID_SNAIL, 855},
            {item::INSECT_ID_LADYBUG, 895}, {item::INSECT_ID_VIOLIN_BEETLE, 935}, {item::INSECT_ID_TIGER_BEETLE, 940},
            {item::INSECT_ID_WHARF_ROACH, 950}, {item::INSECT_ID_FLEA, 960}, {item::INSECT_ID_PILL_BUG, 970},
            {item::INSECT_ID_CENTIPEDE, 990}, {item::INSECT_ID_SPIDER, 1000},
        },
        // 5, period 4
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 50}, {item::INSECT_ID_YELLOW_BUTTERFLY, 100},
            {item::INSECT_ID_TIGER_BUTTERFLY, 130}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 160},
            {item::INSECT_ID_RAJA_B_BUTTERFLY, 170}, {item::INSECT_ID_LONG_LOCUST, 220},
            {item::INSECT_ID_LANTERN_FLY, 250}, {item::INSECT_ID_PONDSKATER, 350}, {item::INSECT_ID_STINKBUG, 360},
            {item::INSECT_ID_SNAIL, 455}, {item::INSECT_ID_VIOLIN_BEETLE, 495}, {item::INSECT_ID_TIGER_BEETLE, 500},
            {item::INSECT_ID_WHARF_ROACH, 510}, {item::INSECT_ID_FLEA, 520}, {item::INSECT_ID_PILL_BUG, 610},
            {item::INSECT_ID_MOSQUITO, 810}, {item::INSECT_ID_CENTIPEDE, 830}, {item::INSECT_ID_SPIDER, 920},
            {item::INSECT_ID_NUM, 1000},
        },
        // 5, period 5
        {
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 10}, {item::INSECT_ID_MOTH, 110}, {item::INSECT_ID_OAK_SILK_MOTH, 120},
            {item::INSECT_ID_STINKBUG, 130}, {item::INSECT_ID_SNAIL, 170}, {item::INSECT_ID_WHARF_ROACH, 180},
            {item::INSECT_ID_FIREFLY, 775}, {item::INSECT_ID_RAINBOW_STAG, 785}, {item::INSECT_ID_GOLIATH_BEETLE, 795},
            {item::INSECT_ID_FLEA, 805}, {item::INSECT_ID_PILL_BUG, 855}, {item::INSECT_ID_MOSQUITO, 925},
            {item::INSECT_ID_CENTIPEDE, 945}, {item::INSECT_ID_SPIDER, 995}, {item::INSECT_ID_TARANTULA, 1000},
        },
    },
    {
        // 6, period 0
        {
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 20}, {item::INSECT_ID_MOTH, 170}, {item::INSECT_ID_OAK_SILK_MOTH, 190},
            {item::INSECT_ID_CICADA_SHELL, 210}, {item::INSECT_ID_LANTERN_FLY, 220}, {item::INSECT_ID_STINKBUG, 230},
            {item::INSECT_ID_SNAIL, 280}, {item::INSECT_ID_LONGHORN_BEETLE, 330}, {item::INSECT_ID_WHARF_ROACH, 340},
            {item::INSECT_ID_FRUIT_BEETLE, 490}, {item::INSECT_ID_SCARAB_BEETLE, 510},
            {item::INSECT_ID_MIYAMA_STAG, 560}, {item::INSECT_ID_SAW_STAG, 590}, {item::INSECT_ID_GIANT_STAG, 610},
            {item::INSECT_ID_RAINBOW_STAG, 620}, {item::INSECT_ID_CYCLOMMATUS_STAG, 630},
            {item::INSECT_ID_GOLDEN_STAG, 635}, {item::INSECT_ID_HORNED_DYNASTID, 705},
            {item::INSECT_ID_HORNED_ATLAS, 715}, {item::INSECT_ID_HORNED_ELEPHANT, 725},
            {item::INSECT_ID_HORNED_HERCULES, 730}, {item::INSECT_ID_GOLIATH_BEETLE, 750}, {item::INSECT_ID_FLEA, 760},
            {item::INSECT_ID_PILL_BUG, 780}, {item::INSECT_ID_MOSQUITO, 800}, {item::INSECT_ID_SPIDER, 850},
            {item::INSECT_ID_TARANTULA, 855}, {item::INSECT_ID_SCORPION, 860}, {item::INSECT_ID_NUM, 1000},
        },
        // 6, period 1
        {
            {item::INSECT_ID_PEACOCK_BUTTERFLY, 10}, {item::INSECT_ID_EMPEROR_BUTTERFLY, 50},
            {item::INSECT_ID_EVENING_CICADA, 300}, {item::INSECT_ID_CICADA_SHELL, 320},
            {item::INSECT_ID_LANTERN_FLY, 340}, {item::INSECT_ID_STINKBUG, 350}, {item::INSECT_ID_SNAIL, 400},
            {item::INSECT_ID_WALKING_STICK, 420}, {item::INSECT_ID_LONGHORN_BEETLE, 470},
            {item::INSECT_ID_WHARF_ROACH, 480}, {item::INSECT_ID_FRUIT_BEETLE, 630},
            {item::INSECT_ID_SCARAB_BEETLE, 650}, {item::INSECT_ID_MIYAMA_STAG, 700}, {item::INSECT_ID_SAW_STAG, 730},
            {item::INSECT_ID_GIANT_STAG, 750}, {item::INSECT_ID_RAINBOW_STAG, 760},
            {item::INSECT_ID_CYCLOMMATUS_STAG, 770}, {item::INSECT_ID_GOLDEN_STAG, 775},
            {item::INSECT_ID_HORNED_DYNASTID, 845}, {item::INSECT_ID_HORNED_ATLAS, 855},
            {item::INSECT_ID_HORNED_ELEPHANT, 865}, {item::INSECT_ID_HORNED_HERCULES, 870},
            {item::INSECT_ID_GOLIATH_BEETLE, 880}, {item::INSECT_ID_FLEA, 890}, {item::INSECT_ID_SPIDER, 970},
            {item::INSECT_ID_NUM, 1000},
        },
        // 6, period 2
        {
            {item::INSECT_ID_TIGER_BUTTERFLY, 10}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 20},
            {item::INSECT_ID_AGRIAS_BUTTERFLY, 30}, {item::INSECT_ID_RAJA_B_BUTTERFLY, 40},
            {item::INSECT_ID_BIRDWING_BUTTERFLY, 45}, {item::INSECT_ID_HONEYBEE, 65}, {item::INSECT_ID_LONG_LOCUST, 85},
            {item::INSECT_ID_MANTIS, 95}, {item::INSECT_ID_ORCHID_MANTIS, 105}, {item::INSECT_ID_BROWN_CICADA, 305},
            {item::INSECT_ID_ROBUST_CICADA, 535}, {item::INSECT_ID_GIANT_CICADA, 635},
            {item::INSECT_ID_WALKER_CICADA, 685}, {item::INSECT_ID_CICADA_SHELL, 705},
            {item::INSECT_ID_DARNER_DRAGONFLY, 745}, {item::INSECT_ID_BANDED_DRAGONFLY, 755},
            {item::INSECT_ID_PONDSKATER, 795}, {item::INSECT_ID_DIVING_BEETLE, 815}, {item::INSECT_ID_STINKBUG, 825},
            {item::INSECT_ID_SNAIL, 855}, {item::INSECT_ID_WALKING_LEAF, 860}, {item::INSECT_ID_LONGHORN_BEETLE, 880},
            {item::INSECT_ID_TIGER_BEETLE, 885}, {item::INSECT_ID_WHARF_ROACH, 895},
            {item::INSECT_ID_FRUIT_BEETLE, 925}, {item::INSECT_ID_JEWEL_BEETLE, 945},
            {item::INSECT_ID_MIYAMA_STAG, 955}, {item::INSECT_ID_SAW_STAG, 965}, {item::INSECT_ID_FLEA, 975},
            {item::INSECT_ID_NUM, 1000},
        },
        // 6, period 3
        {
            {item::INSECT_ID_TIGER_BUTTERFLY, 20}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 40},
            {item::INSECT_ID_AGRIAS_BUTTERFLY, 50}, {item::INSECT_ID_RAJA_B_BUTTERFLY, 70},
            {item::INSECT_ID_LONG_LOCUST, 90}, {item::INSECT_ID_MANTIS, 100}, {item::INSECT_ID_ORCHID_MANTIS, 110},
            {item::INSECT_ID_BROWN_CICADA, 250}, {item::INSECT_ID_ROBUST_CICADA, 340},
            {item::INSECT_ID_GIANT_CICADA, 400}, {item::INSECT_ID_WALKER_CICADA, 450},
            {item::INSECT_ID_EVENING_CICADA, 610}, {item::INSECT_ID_CICADA_SHELL, 630},
            {item::INSECT_ID_LANTERN_FLY, 640}, {item::INSECT_ID_DARNER_DRAGONFLY, 670},
            {item::INSECT_ID_BANDED_DRAGONFLY, 690}, {item::INSECT_ID_PONDSKATER, 730},
            {item::INSECT_ID_DIVING_BEETLE, 740}, {item::INSECT_ID_STINKBUG, 750}, {item::INSECT_ID_SNAIL, 780},
            {item::INSECT_ID_GRASSHOPPER, 820}, {item::INSECT_ID_WALKING_LEAF, 830},
            {item::INSECT_ID_LONGHORN_BEETLE, 850}, {item::INSECT_ID_TIGER_BEETLE, 855},
            {item::INSECT_ID_WHARF_ROACH, 865}, {item::INSECT_ID_FRUIT_BEETLE, 905},
            {item::INSECT_ID_JEWEL_BEETLE, 935}, {item::INSECT_ID_MIYAMA_STAG, 965}, {item::INSECT_ID_SAW_STAG, 975},
            {item::INSECT_ID_FLEA, 985}, {item::INSECT_ID_CENTIPEDE, 995}, {item::INSECT_ID_NUM, 1000},
        },
        // 6, period 4
        {
            {item::INSECT_ID_LONG_LOCUST, 20}, {item::INSECT_ID_EVENING_CICADA, 390},
            {item::INSECT_ID_CICADA_SHELL, 410}, {item::INSECT_ID_LANTERN_FLY, 430}, {item::INSECT_ID_PONDSKATER, 480},
            {item::INSECT_ID_STINKBUG, 490}, {item::INSECT_ID_SNAIL, 530}, {item::INSECT_ID_WALKING_STICK, 550},
            {item::INSECT_ID_LONGHORN_BEETLE, 570}, {item::INSECT_ID_TIGER_BEETLE, 575},
            {item::INSECT_ID_WHARF_ROACH, 585}, {item::INSECT_ID_FRUIT_BEETLE, 685}, {item::INSECT_ID_MIYAMA_STAG, 705},
            {item::INSECT_ID_SAW_STAG, 715}, {item::INSECT_ID_RAINBOW_STAG, 720},
            {item::INSECT_ID_CYCLOMMATUS_STAG, 725}, {item::INSECT_ID_GOLDEN_STAG, 730},
            {item::INSECT_ID_HORNED_DYNASTID, 760}, {item::INSECT_ID_HORNED_ATLAS, 765},
            {item::INSECT_ID_HORNED_ELEPHANT, 770}, {item::INSECT_ID_HORNED_HERCULES, 775},
            {item::INSECT_ID_GOLIATH_BEETLE, 785}, {item::INSECT_ID_FLEA, 795}, {item::INSECT_ID_MOSQUITO, 975},
            {item::INSECT_ID_CENTIPEDE, 995}, {item::INSECT_ID_NUM, 1000},
        },
        // 6, period 5
        {
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 10}, {item::INSECT_ID_MOTH, 130}, {item::INSECT_ID_OAK_SILK_MOTH, 140},
            {item::INSECT_ID_CICADA_SHELL, 160}, {item::INSECT_ID_LANTERN_FLY, 170}, {item::INSECT_ID_STINKBUG, 180},
            {item::INSECT_ID_SNAIL, 240}, {item::INSECT_ID_WHARF_ROACH, 250}, {item::INSECT_ID_FRUIT_BEETLE, 400},
            {item::INSECT_ID_MIYAMA_STAG, 450}, {item::INSECT_ID_SAW_STAG, 480}, {item::INSECT_ID_RAINBOW_STAG, 490},
            {item::INSECT_ID_CYCLOMMATUS_STAG, 500}, {item::INSECT_ID_GOLDEN_STAG, 505},
            {item::INSECT_ID_HORNED_DYNASTID, 555}, {item::INSECT_ID_HORNED_ATLAS, 565},
            {item::INSECT_ID_HORNED_ELEPHANT, 575}, {item::INSECT_ID_HORNED_HERCULES, 580},
            {item::INSECT_ID_GOLIATH_BEETLE, 600}, {item::INSECT_ID_FLEA, 610}, {item::INSECT_ID_PILL_BUG, 690},
            {item::INSECT_ID_MOSQUITO, 880}, {item::INSECT_ID_CENTIPEDE, 910}, {item::INSECT_ID_SPIDER, 990},
            {item::INSECT_ID_TARANTULA, 995}, {item::INSECT_ID_SCORPION, 1000},
        },
    },
    {
        // 7, period 0
        {
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 10}, {item::INSECT_ID_MOTH, 170}, {item::INSECT_ID_OAK_SILK_MOTH, 190},
            {item::INSECT_ID_CICADA_SHELL, 210}, {item::INSECT_ID_LANTERN_FLY, 240}, {item::INSECT_ID_STINKBUG, 250},
            {item::INSECT_ID_SNAIL, 300}, {item::INSECT_ID_LONGHORN_BEETLE, 350}, {item::INSECT_ID_WHARF_ROACH, 360},
            {item::INSECT_ID_FRUIT_BEETLE, 510}, {item::INSECT_ID_SCARAB_BEETLE, 530},
            {item::INSECT_ID_MIYAMA_STAG, 580}, {item::INSECT_ID_SAW_STAG, 610}, {item::INSECT_ID_GIANT_STAG, 630},
            {item::INSECT_ID_RAINBOW_STAG, 640}, {item::INSECT_ID_CYCLOMMATUS_STAG, 650},
            {item::INSECT_ID_GOLDEN_STAG, 655}, {item::INSECT_ID_HORNED_DYNASTID, 725},
            {item::INSECT_ID_HORNED_ATLAS, 735}, {item::INSECT_ID_HORNED_ELEPHANT, 745},
            {item::INSECT_ID_HORNED_HERCULES, 750}, {item::INSECT_ID_GOLIATH_BEETLE, 770}, {item::INSECT_ID_FLEA, 780},
            {item::INSECT_ID_PILL_BUG, 800}, {item::INSECT_ID_MOSQUITO, 820}, {item::INSECT_ID_HOUSE_CENTIPEDE, 840},
            {item::INSECT_ID_SPIDER, 890}, {item::INSECT_ID_TARANTULA, 895}, {item::INSECT_ID_SCORPION, 900},
            {item::INSECT_ID_NUM, 1000},
        },
        // 7, period 1
        {
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 40}, {item::INSECT_ID_EVENING_CICADA, 290},
            {item::INSECT_ID_CICADA_SHELL, 310}, {item::INSECT_ID_LANTERN_FLY, 340}, {item::INSECT_ID_STINKBUG, 350},
            {item::INSECT_ID_SNAIL, 400}, {item::INSECT_ID_WALKING_STICK, 420}, {item::INSECT_ID_LONGHORN_BEETLE, 470},
            {item::INSECT_ID_WHARF_ROACH, 480}, {item::INSECT_ID_FRUIT_BEETLE, 630},
            {item::INSECT_ID_SCARAB_BEETLE, 650}, {item::INSECT_ID_MIYAMA_STAG, 720}, {item::INSECT_ID_SAW_STAG, 770},
            {item::INSECT_ID_GIANT_STAG, 790}, {item::INSECT_ID_RAINBOW_STAG, 800},
            {item::INSECT_ID_CYCLOMMATUS_STAG, 820}, {item::INSECT_ID_GOLDEN_STAG, 825},
            {item::INSECT_ID_HORNED_DYNASTID, 895}, {item::INSECT_ID_HORNED_ATLAS, 905},
            {item::INSECT_ID_HORNED_ELEPHANT, 925}, {item::INSECT_ID_HORNED_HERCULES, 930},
            {item::INSECT_ID_GOLIATH_BEETLE, 950}, {item::INSECT_ID_FLEA, 960}, {item::INSECT_ID_HOUSE_CENTIPEDE, 980},
            {item::INSECT_ID_NUM, 1000},
        },
        // 7, period 2
        {
            {item::INSECT_ID_TIGER_BUTTERFLY, 10}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 20},
            {item::INSECT_ID_AGRIAS_BUTTERFLY, 30}, {item::INSECT_ID_RAJA_B_BUTTERFLY, 40},
            {item::INSECT_ID_BIRDWING_BUTTERFLY, 45}, {item::INSECT_ID_LONG_LOCUST, 75},
            {item::INSECT_ID_MIGRATORY_LOCUST, 95}, {item::INSECT_ID_RICE_GRASSHOPPER, 115},
            {item::INSECT_ID_MANTIS, 135}, {item::INSECT_ID_ORCHID_MANTIS, 145}, {item::INSECT_ID_BROWN_CICADA, 335},
            {item::INSECT_ID_ROBUST_CICADA, 530}, {item::INSECT_ID_GIANT_CICADA, 650},
            {item::INSECT_ID_WALKER_CICADA, 730}, {item::INSECT_ID_CICADA_SHELL, 750},
            {item::INSECT_ID_DARNER_DRAGONFLY, 780}, {item::INSECT_ID_BANDED_DRAGONFLY, 800},
            {item::INSECT_ID_PONDSKATER, 820}, {item::INSECT_ID_DIVING_BEETLE, 830}, {item::INSECT_ID_STINKBUG, 840},
            {item::INSECT_ID_SNAIL, 850}, {item::INSECT_ID_GRASSHOPPER, 870}, {item::INSECT_ID_WALKING_LEAF, 880},
            {item::INSECT_ID_LONGHORN_BEETLE, 900}, {item::INSECT_ID_TIGER_BEETLE, 905},
            {item::INSECT_ID_WHARF_ROACH, 915}, {item::INSECT_ID_FRUIT_BEETLE, 950},
            {item::INSECT_ID_JEWEL_BEETLE, 970}, {item::INSECT_ID_MIYAMA_STAG, 980}, {item::INSECT_ID_SAW_STAG, 990},
            {item::INSECT_ID_FLEA, 1000},
        },
        // 7, period 3
        {
            {item::INSECT_ID_TIGER_BUTTERFLY, 20}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 40},
            {item::INSECT_ID_AGRIAS_BUTTERFLY, 50}, {item::INSECT_ID_RAJA_B_BUTTERFLY, 70},
            {item::INSECT_ID_LONG_LOCUST, 120}, {item::INSECT_ID_MIGRATORY_LOCUST, 140},
            {item::INSECT_ID_RICE_GRASSHOPPER, 160}, {item::INSECT_ID_MANTIS, 190},
            {item::INSECT_ID_ORCHID_MANTIS, 210}, {item::INSECT_ID_BROWN_CICADA, 260},
            {item::INSECT_ID_ROBUST_CICADA, 320}, {item::INSECT_ID_GIANT_CICADA, 380},
            {item::INSECT_ID_WALKER_CICADA, 465}, {item::INSECT_ID_EVENING_CICADA, 545},
            {item::INSECT_ID_CICADA_SHELL, 565}, {item::INSECT_ID_LANTERN_FLY, 575},
            {item::INSECT_ID_DARNER_DRAGONFLY, 655}, {item::INSECT_ID_BANDED_DRAGONFLY, 675},
            {item::INSECT_ID_PONDSKATER, 695}, {item::INSECT_ID_DIVING_BEETLE, 705}, {item::INSECT_ID_STINKBUG, 715},
            {item::INSECT_ID_SNAIL, 725}, {item::INSECT_ID_GRASSHOPPER, 815}, {item::INSECT_ID_WALKING_LEAF, 825},
            {item::INSECT_ID_LONGHORN_BEETLE, 845}, {item::INSECT_ID_TIGER_BEETLE, 850},
            {item::INSECT_ID_WHARF_ROACH, 860}, {item::INSECT_ID_FRUIT_BEETLE, 910},
            {item::INSECT_ID_JEWEL_BEETLE, 940}, {item::INSECT_ID_MIYAMA_STAG, 960}, {item::INSECT_ID_SAW_STAG, 970},
            {item::INSECT_ID_FLEA, 980}, {item::INSECT_ID_CENTIPEDE, 1000},
        },
        // 7, period 4
        {
            {item::INSECT_ID_LONG_LOCUST, 20}, {item::INSECT_ID_MIGRATORY_LOCUST, 40},
            {item::INSECT_ID_RICE_GRASSHOPPER, 60}, {item::INSECT_ID_EVENING_CICADA, 315},
            {item::INSECT_ID_CICADA_SHELL, 335}, {item::INSECT_ID_LANTERN_FLY, 355},
            {item::INSECT_ID_PETALTAIL_DRAGONFLY, 360}, {item::INSECT_ID_PONDSKATER, 410},
            {item::INSECT_ID_STINKBUG, 420}, {item::INSECT_ID_SNAIL, 460}, {item::INSECT_ID_WALKING_STICK, 480},
            {item::INSECT_ID_LONGHORN_BEETLE, 500}, {item::INSECT_ID_TIGER_BEETLE, 505},
            {item::INSECT_ID_WHARF_ROACH, 515}, {item::INSECT_ID_FRUIT_BEETLE, 650}, {item::INSECT_ID_MIYAMA_STAG, 680},
            {item::INSECT_ID_SAW_STAG, 690}, {item::INSECT_ID_RAINBOW_STAG, 695},
            {item::INSECT_ID_CYCLOMMATUS_STAG, 700}, {item::INSECT_ID_GOLDEN_STAG, 705},
            {item::INSECT_ID_HORNED_DYNASTID, 735}, {item::INSECT_ID_HORNED_ATLAS, 740},
            {item::INSECT_ID_HORNED_ELEPHANT, 745}, {item::INSECT_ID_HORNED_HERCULES, 750},
            {item::INSECT_ID_GOLIATH_BEETLE, 760}, {item::INSECT_ID_FLEA, 770}, {item::INSECT_ID_MOSQUITO, 980},
            {item::INSECT_ID_CENTIPEDE, 1000},
        },
        // 7, period 5
        {
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 10}, {item::INSECT_ID_MOTH, 120}, {item::INSECT_ID_OAK_SILK_MOTH, 130},
            {item::INSECT_ID_CICADA_SHELL, 150}, {item::INSECT_ID_LANTERN_FLY, 160}, {item::INSECT_ID_STINKBUG, 170},
            {item::INSECT_ID_SNAIL, 230}, {item::INSECT_ID_WHARF_ROACH, 240}, {item::INSECT_ID_FRUIT_BEETLE, 380},
            {item::INSECT_ID_MIYAMA_STAG, 440}, {item::INSECT_ID_SAW_STAG, 470}, {item::INSECT_ID_RAINBOW_STAG, 480},
            {item::INSECT_ID_CYCLOMMATUS_STAG, 490}, {item::INSECT_ID_GOLDEN_STAG, 495},
            {item::INSECT_ID_HORNED_DYNASTID, 545}, {item::INSECT_ID_HORNED_ATLAS, 565},
            {item::INSECT_ID_HORNED_ELEPHANT, 575}, {item::INSECT_ID_HORNED_HERCULES, 580},
            {item::INSECT_ID_GOLIATH_BEETLE, 600}, {item::INSECT_ID_FLEA, 610}, {item::INSECT_ID_PILL_BUG, 690},
            {item::INSECT_ID_MOSQUITO, 860}, {item::INSECT_ID_HOUSE_CENTIPEDE, 880}, {item::INSECT_ID_CENTIPEDE, 910},
            {item::INSECT_ID_SPIDER, 990}, {item::INSECT_ID_TARANTULA, 995}, {item::INSECT_ID_SCORPION, 1000},
        },
    },
    {
        // 8, period 0
        {
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 10}, {item::INSECT_ID_MOTH, 110}, {item::INSECT_ID_OAK_SILK_MOTH, 120},
            {item::INSECT_ID_LANTERN_FLY, 140}, {item::INSECT_ID_STINKBUG, 150}, {item::INSECT_ID_SNAIL, 190},
            {item::INSECT_ID_CRICKET, 480}, {item::INSECT_ID_BELL_CRICKET, 730}, {item::INSECT_ID_WHARF_ROACH, 740},
            {item::INSECT_ID_FRUIT_BEETLE, 800}, {item::INSECT_ID_RAINBOW_STAG, 810},
            {item::INSECT_ID_GOLIATH_BEETLE, 820}, {item::INSECT_ID_FLEA, 825}, {item::INSECT_ID_PILL_BUG, 875},
            {item::INSECT_ID_MOSQUITO, 915}, {item::INSECT_ID_HOUSE_CENTIPEDE, 935}, {item::INSECT_ID_SPIDER, 990},
            {item::INSECT_ID_SCORPION, 995}, {item::INSECT_ID_NUM, 1000},
        },
        // 8, period 1
        {
            {item::INSECT_ID_MONARCH_BUTTERFLY, 60}, {item::INSECT_ID_EMPEROR_BUTTERFLY, 70},
            {item::INSECT_ID_LANTERN_FLY, 80}, {item::INSECT_ID_STINKBUG, 90}, {item::INSECT_ID_SNAIL, 140},
            {item::INSECT_ID_CRICKET, 410}, {item::INSECT_ID_BELL_CRICKET, 630}, {item::INSECT_ID_WALKING_STICK, 660},
            {item::INSECT_ID_VIOLIN_BEETLE, 700}, {item::INSECT_ID_WHARF_ROACH, 710},
            {item::INSECT_ID_FRUIT_BEETLE, 770}, {item::INSECT_ID_RAINBOW_STAG, 780},
            {item::INSECT_ID_GOLIATH_BEETLE, 790}, {item::INSECT_ID_FLEA, 795}, {item::INSECT_ID_PILL_BUG, 885},
            {item::INSECT_ID_HOUSE_CENTIPEDE, 905}, {item::INSECT_ID_SPIDER, 995}, {item::INSECT_ID_NUM, 1000},
        },
        // 8, period 2
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 10}, {item::INSECT_ID_YELLOW_BUTTERFLY, 20},
            {item::INSECT_ID_TIGER_BUTTERFLY, 40}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 60},
            {item::INSECT_ID_MONARCH_BUTTERFLY, 200}, {item::INSECT_ID_AGRIAS_BUTTERFLY, 210},
            {item::INSECT_ID_RAJA_B_BUTTERFLY, 220}, {item::INSECT_ID_BIRDWING_BUTTERFLY, 225},
            {item::INSECT_ID_LONG_LOCUST, 365}, {item::INSECT_ID_MIGRATORY_LOCUST, 465},
            {item::INSECT_ID_RICE_GRASSHOPPER, 485}, {item::INSECT_ID_MANTIS, 545},
            {item::INSECT_ID_ORCHID_MANTIS, 575}, {item::INSECT_ID_WALKER_CICADA, 595},
            {item::INSECT_ID_RED_DRAGONFLY, 655}, {item::INSECT_ID_PONDSKATER, 675},
            {item::INSECT_ID_DIVING_BEETLE, 695}, {item::INSECT_ID_STINKBUG, 705}, {item::INSECT_ID_SNAIL, 745},
            {item::INSECT_ID_GRASSHOPPER, 855}, {item::INSECT_ID_WALKING_LEAF, 865},
            {item::INSECT_ID_WALKING_STICK, 885}, {item::INSECT_ID_VIOLIN_BEETLE, 925},
            {item::INSECT_ID_TIGER_BEETLE, 930}, {item::INSECT_ID_WHARF_ROACH, 940}, {item::INSECT_ID_FLEA, 945},
            {item::INSECT_ID_PILL_BUG, 955}, {item::INSECT_ID_SPIDER, 965}, {item::INSECT_ID_NUM, 1000},
        },
        // 8, period 3
        {
            {item::INSECT_ID_MONARCH_BUTTERFLY, 130}, {item::INSECT_ID_AGRIAS_BUTTERFLY, 140},
            {item::INSECT_ID_RAJA_B_BUTTERFLY, 160}, {item::INSECT_ID_LONG_LOCUST, 230},
            {item::INSECT_ID_MIGRATORY_LOCUST, 260}, {item::INSECT_ID_RICE_GRASSHOPPER, 280},
            {item::INSECT_ID_MANTIS, 320}, {item::INSECT_ID_ORCHID_MANTIS, 340}, {item::INSECT_ID_WALKER_CICADA, 350},
            {item::INSECT_ID_LANTERN_FLY, 360}, {item::INSECT_ID_RED_DRAGONFLY, 690}, {item::INSECT_ID_PONDSKATER, 720},
            {item::INSECT_ID_DIVING_BEETLE, 730}, {item::INSECT_ID_STINKBUG, 740}, {item::INSECT_ID_SNAIL, 770},
            {item::INSECT_ID_GRASSHOPPER, 880}, {item::INSECT_ID_WALKING_LEAF, 890},
            {item::INSECT_ID_WALKING_STICK, 910}, {item::INSECT_ID_VIOLIN_BEETLE, 940},
            {item::INSECT_ID_TIGER_BEETLE, 945}, {item::INSECT_ID_WHARF_ROACH, 955}, {item::INSECT_ID_FLEA, 960},
            {item::INSECT_ID_PILL_BUG, 970}, {item::INSECT_ID_CENTIPEDE, 980}, {item::INSECT_ID_SPIDER, 990},
            {item::INSECT_ID_NUM, 1000},
        },
        // 8, period 4
        {
            {item::INSECT_ID_LONG_LOCUST, 100}, {item::INSECT_ID_MIGRATORY_LOCUST, 180},
            {item::INSECT_ID_RICE_GRASSHOPPER, 200}, {item::INSECT_ID_LANTERN_FLY, 220},
            {item::INSECT_ID_RED_DRAGONFLY, 270}, {item::INSECT_ID_PETALTAIL_DRAGONFLY, 275},
            {item::INSECT_ID_PONDSKATER, 305}, {item::INSECT_ID_STINKBUG, 315}, {item::INSECT_ID_SNAIL, 355},
            {item::INSECT_ID_CRICKET, 585}, {item::INSECT_ID_BELL_CRICKET, 775}, {item::INSECT_ID_WALKING_STICK, 805},
            {item::INSECT_ID_TIGER_BEETLE, 810}, {item::INSECT_ID_WHARF_ROACH, 820}, {item::INSECT_ID_FLEA, 825},
            {item::INSECT_ID_PILL_BUG, 885}, {item::INSECT_ID_MOSQUITO, 935}, {item::INSECT_ID_CENTIPEDE, 955},
            {item::INSECT_ID_SPIDER, 995}, {item::INSECT_ID_NUM, 1000},
        },
        // 8, period 5
        {
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 10}, {item::INSECT_ID_MOTH, 60}, {item::INSECT_ID_OAK_SILK_MOTH, 70},
            {item::INSECT_ID_STINKBUG, 80}, {item::INSECT_ID_SNAIL, 120}, {item::INSECT_ID_CRICKET, 460},
            {item::INSECT_ID_BELL_CRICKET, 710}, {item::INSECT_ID_WHARF_ROACH, 720},
            {item::INSECT_ID_FRUIT_BEETLE, 750}, {item::INSECT_ID_RAINBOW_STAG, 760},
            {item::INSECT_ID_GOLIATH_BEETLE, 770}, {item::INSECT_ID_FLEA, 775}, {item::INSECT_ID_PILL_BUG, 835},
            {item::INSECT_ID_MOSQUITO, 885}, {item::INSECT_ID_HOUSE_CENTIPEDE, 915}, {item::INSECT_ID_CENTIPEDE, 935},
            {item::INSECT_ID_SPIDER, 985}, {item::INSECT_ID_SCORPION, 990}, {item::INSECT_ID_NUM, 1000},
        },
    },
    {
        // 9, period 0
        {
            {item::INSECT_ID_STINKBUG, 10}, {item::INSECT_ID_CRICKET, 330}, {item::INSECT_ID_BELL_CRICKET, 550},
            {item::INSECT_ID_BAGWORM, 600}, {item::INSECT_ID_WHARF_ROACH, 605}, {item::INSECT_ID_FLEA, 610},
            {item::INSECT_ID_PILL_BUG, 700}, {item::INSECT_ID_HOUSE_CENTIPEDE, 720}, {item::INSECT_ID_SPIDER, 770},
            {item::INSECT_ID_NUM, 1000},
        },
        // 9, period 1
        {
            {item::INSECT_ID_MONARCH_BUTTERFLY, 30}, {item::INSECT_ID_STINKBUG, 40}, {item::INSECT_ID_CRICKET, 290},
            {item::INSECT_ID_BELL_CRICKET, 450}, {item::INSECT_ID_WALKING_STICK, 480}, {item::INSECT_ID_BAGWORM, 530},
            {item::INSECT_ID_VIOLIN_BEETLE, 570}, {item::INSECT_ID_TIGER_BEETLE, 575},
            {item::INSECT_ID_WHARF_ROACH, 580}, {item::INSECT_ID_FLEA, 585}, {item::INSECT_ID_PILL_BUG, 675},
            {item::INSECT_ID_HOUSE_CENTIPEDE, 695}, {item::INSECT_ID_SPIDER, 745}, {item::INSECT_ID_NUM, 1000},
        },
        // 9, period 2
        {
            {item::INSECT_ID_MONARCH_BUTTERFLY, 330}, {item::INSECT_ID_LONG_LOCUST, 470},
            {item::INSECT_ID_MIGRATORY_LOCUST, 570}, {item::INSECT_ID_RICE_GRASSHOPPER, 600},
            {item::INSECT_ID_MANTIS, 660}, {item::INSECT_ID_ORCHID_MANTIS, 690}, {item::INSECT_ID_RED_DRAGONFLY, 750},
            {item::INSECT_ID_STINKBUG, 760}, {item::INSECT_ID_WALKING_STICK, 780}, {item::INSECT_ID_LADYBUG, 880},
            {item::INSECT_ID_VIOLIN_BEETLE, 920}, {item::INSECT_ID_TIGER_BEETLE, 925},
            {item::INSECT_ID_WHARF_ROACH, 930}, {item::INSECT_ID_FLEA, 935}, {item::INSECT_ID_PILL_BUG, 955},
            {item::INSECT_ID_SPIDER, 975}, {item::INSECT_ID_NUM, 1000},
        },
        // 9, period 3
        {
            {item::INSECT_ID_MONARCH_BUTTERFLY, 250}, {item::INSECT_ID_LONG_LOCUST, 300},
            {item::INSECT_ID_MIGRATORY_LOCUST, 320}, {item::INSECT_ID_RICE_GRASSHOPPER, 350},
            {item::INSECT_ID_MANTIS, 390}, {item::INSECT_ID_ORCHID_MANTIS, 410}, {item::INSECT_ID_RED_DRAGONFLY, 870},
            {item::INSECT_ID_STINKBUG, 880}, {item::INSECT_ID_WALKING_STICK, 900}, {item::INSECT_ID_LADYBUG, 920},
            {item::INSECT_ID_VIOLIN_BEETLE, 950}, {item::INSECT_ID_TIGER_BEETLE, 955},
            {item::INSECT_ID_WHARF_ROACH, 960}, {item::INSECT_ID_FLEA, 965}, {item::INSECT_ID_PILL_BUG, 985},
            {item::INSECT_ID_CENTIPEDE, 995}, {item::INSECT_ID_NUM, 1000},
        },
        // 9, period 4
        {
            {item::INSECT_ID_LONG_LOCUST, 90}, {item::INSECT_ID_MIGRATORY_LOCUST, 150},
            {item::INSECT_ID_RICE_GRASSHOPPER, 180}, {item::INSECT_ID_RED_DRAGONFLY, 400},
            {item::INSECT_ID_PETALTAIL_DRAGONFLY, 405}, {item::INSECT_ID_STINKBUG, 415}, {item::INSECT_ID_CRICKET, 635},
            {item::INSECT_ID_BELL_CRICKET, 795}, {item::INSECT_ID_WALKING_STICK, 825}, {item::INSECT_ID_BAGWORM, 875},
            {item::INSECT_ID_WHARF_ROACH, 880}, {item::INSECT_ID_FLEA, 885}, {item::INSECT_ID_PILL_BUG, 975},
            {item::INSECT_ID_CENTIPEDE, 995}, {item::INSECT_ID_NUM, 1000},
        },
        // 9, period 5
        {
            {item::INSECT_ID_STINKBUG, 10}, {item::INSECT_ID_CRICKET, 360}, {item::INSECT_ID_BELL_CRICKET, 580},
            {item::INSECT_ID_BAGWORM, 630}, {item::INSECT_ID_WHARF_ROACH, 635}, {item::INSECT_ID_FLEA, 640},
            {item::INSECT_ID_PILL_BUG, 730}, {item::INSECT_ID_HOUSE_CENTIPEDE, 750}, {item::INSECT_ID_CENTIPEDE, 770},
            {item::INSECT_ID_NUM, 1000},
        },
    },
    {
        // 10, period 0
        {
            {item::INSECT_ID_CRICKET, 150}, {item::INSECT_ID_MOLE_CRICKET, 180}, {item::INSECT_ID_BAGWORM, 260},
            {item::INSECT_ID_WHARF_ROACH, 265}, {item::INSECT_ID_FLEA, 270}, {item::INSECT_ID_PILL_BUG, 420},
            {item::INSECT_ID_NUM, 1000},
        },
        // 10, period 1
        {
            {item::INSECT_ID_CRICKET, 90}, {item::INSECT_ID_MOLE_CRICKET, 120}, {item::INSECT_ID_WALKING_STICK, 150},
            {item::INSECT_ID_BAGWORM, 230}, {item::INSECT_ID_WHARF_ROACH, 235}, {item::INSECT_ID_FLEA, 240},
            {item::INSECT_ID_PILL_BUG, 390}, {item::INSECT_ID_NUM, 1000},
        },
        // 10, period 2
        {
            {item::INSECT_ID_MONARCH_BUTTERFLY, 200}, {item::INSECT_ID_LONG_LOCUST, 300},
            {item::INSECT_ID_MIGRATORY_LOCUST, 380}, {item::INSECT_ID_RICE_GRASSHOPPER, 390},
            {item::INSECT_ID_MANTIS, 450}, {item::INSECT_ID_ORCHID_MANTIS, 490}, {item::INSECT_ID_MOLE_CRICKET, 520},
            {item::INSECT_ID_WALKING_STICK, 540}, {item::INSECT_ID_BAGWORM, 690}, {item::INSECT_ID_VIOLIN_BEETLE, 730},
            {item::INSECT_ID_WHARF_ROACH, 735}, {item::INSECT_ID_FLEA, 740}, {item::INSECT_ID_PILL_BUG, 890},
            {item::INSECT_ID_NUM, 1000},
        },
        // 10, period 3
        {
            {item::INSECT_ID_MONARCH_BUTTERFLY, 150}, {item::INSECT_ID_LONG_LOCUST, 210},
            {item::INSECT_ID_MIGRATORY_LOCUST, 240}, {item::INSECT_ID_RICE_GRASSHOPPER, 250},
            {item::INSECT_ID_MANTIS, 290}, {item::INSECT_ID_ORCHID_MANTIS, 310}, {item::INSECT_ID_MOLE_CRICKET, 340},
            {item::INSECT_ID_WALKING_STICK, 360}, {item::INSECT_ID_BAGWORM, 510}, {item::INSECT_ID_VIOLIN_BEETLE, 560},
            {item::INSECT_ID_WHARF_ROACH, 565}, {item::INSECT_ID_FLEA, 570}, {item::INSECT_ID_PILL_BUG, 720},
            {item::INSECT_ID_CENTIPEDE, 740}, {item::INSECT_ID_NUM, 1000},
        },
        // 10, period 4
        {
            {item::INSECT_ID_LONG_LOCUST, 70}, {item::INSECT_ID_MIGRATORY_LOCUST, 110},
            {item::INSECT_ID_RICE_GRASSHOPPER, 120}, {item::INSECT_ID_CRICKET, 210},
            {item::INSECT_ID_MOLE_CRICKET, 240}, {item::INSECT_ID_WALKING_STICK, 270}, {item::INSECT_ID_BAGWORM, 420},
            {item::INSECT_ID_WHARF_ROACH, 425}, {item::INSECT_ID_FLEA, 430}, {item::INSECT_ID_PILL_BUG, 580},
            {item::INSECT_ID_CENTIPEDE, 600}, {item::INSECT_ID_NUM, 1000},
        },
        // 10, period 5
        {
            {item::INSECT_ID_CRICKET, 150}, {item::INSECT_ID_MOLE_CRICKET, 180}, {item::INSECT_ID_BAGWORM, 260},
            {item::INSECT_ID_WHARF_ROACH, 265}, {item::INSECT_ID_FLEA, 270}, {item::INSECT_ID_PILL_BUG, 420},
            {item::INSECT_ID_CENTIPEDE, 440}, {item::INSECT_ID_NUM, 1000},
        },
    },
    {
        // 11, period 0
        {
            {item::INSECT_ID_MOLE_CRICKET, 30}, {item::INSECT_ID_BAGWORM, 80}, {item::INSECT_ID_DUNG_BEETLE, 100},
            {item::INSECT_ID_WHARF_ROACH, 105}, {item::INSECT_ID_PILL_BUG, 255}, {item::INSECT_ID_SNOWFLAKE, 305},
            {item::INSECT_ID_NUM, 1000},
        },
        // 11, period 1
        {
            {item::INSECT_ID_MOLE_CRICKET, 30}, {item::INSECT_ID_BAGWORM, 80}, {item::INSECT_ID_DUNG_BEETLE, 100},
            {item::INSECT_ID_WHARF_ROACH, 105}, {item::INSECT_ID_PILL_BUG, 255}, {item::INSECT_ID_SNOWFLAKE, 305},
            {item::INSECT_ID_NUM, 1000},
        },
        // 11, period 2
        {
            {item::INSECT_ID_MOLE_CRICKET, 30}, {item::INSECT_ID_BAGWORM, 130}, {item::INSECT_ID_WHARF_ROACH, 135},
            {item::INSECT_ID_PILL_BUG, 285}, {item::INSECT_ID_SNOWFLAKE, 335}, {item::INSECT_ID_NUM, 1000},
        },
        // 11, period 3
        {
            {item::INSECT_ID_MOLE_CRICKET, 30}, {item::INSECT_ID_BAGWORM, 130}, {item::INSECT_ID_WHARF_ROACH, 135},
            {item::INSECT_ID_PILL_BUG, 285}, {item::INSECT_ID_CENTIPEDE, 305}, {item::INSECT_ID_SNOWFLAKE, 355},
            {item::INSECT_ID_NUM, 1000},
        },
        // 11, period 4
        {
            {item::INSECT_ID_MOLE_CRICKET, 30}, {item::INSECT_ID_BAGWORM, 130}, {item::INSECT_ID_DUNG_BEETLE, 140},
            {item::INSECT_ID_WHARF_ROACH, 145}, {item::INSECT_ID_PILL_BUG, 295}, {item::INSECT_ID_CENTIPEDE, 315},
            {item::INSECT_ID_SNOWFLAKE, 365}, {item::INSECT_ID_NUM, 1000},
        },
        // 11, period 5
        {
            {item::INSECT_ID_MOLE_CRICKET, 30}, {item::INSECT_ID_BAGWORM, 80}, {item::INSECT_ID_DUNG_BEETLE, 90},
            {item::INSECT_ID_WHARF_ROACH, 95}, {item::INSECT_ID_PILL_BUG, 245}, {item::INSECT_ID_CENTIPEDE, 265},
            {item::INSECT_ID_SNOWFLAKE, 315}, {item::INSECT_ID_NUM, 1000},
        },
    },
};

// 0x0086F824
extern const BsInsectFieldMgr::SpawnEntry g_IslandInsectSpawnTables[14][INSECT_PERIOD_NUM][31] = {
    {
        // 0, period 0
        {
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 40}, {item::INSECT_ID_OAK_SILK_MOTH, 60},
            {item::INSECT_ID_LANTERN_FLY, 90}, {item::INSECT_ID_SNAIL, 140}, {item::INSECT_ID_LONGHORN_BEETLE, 190},
            {item::INSECT_ID_WHARF_ROACH, 240}, {item::INSECT_ID_HERMIT_CRAB, 270}, {item::INSECT_ID_FRUIT_BEETLE, 470},
            {item::INSECT_ID_SCARAB_BEETLE, 480}, {item::INSECT_ID_MIYAMA_STAG, 510}, {item::INSECT_ID_SAW_STAG, 540},
            {item::INSECT_ID_GIANT_STAG, 560}, {item::INSECT_ID_RAINBOW_STAG, 570},
            {item::INSECT_ID_CYCLOMMATUS_STAG, 580}, {item::INSECT_ID_GOLDEN_STAG, 590},
            {item::INSECT_ID_HORNED_DYNASTID, 740}, {item::INSECT_ID_HORNED_ATLAS, 750},
            {item::INSECT_ID_HORNED_ELEPHANT, 760}, {item::INSECT_ID_HORNED_HERCULES, 765},
            {item::INSECT_ID_GOLIATH_BEETLE, 775}, {item::INSECT_ID_PILL_BUG, 795}, {item::INSECT_ID_NUM, 1000},
        },
        // 0, period 1
        {
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 60}, {item::INSECT_ID_LANTERN_FLY, 90}, {item::INSECT_ID_SNAIL, 140},
            {item::INSECT_ID_WALKING_STICK, 240}, {item::INSECT_ID_LONGHORN_BEETLE, 290},
            {item::INSECT_ID_WHARF_ROACH, 340}, {item::INSECT_ID_HERMIT_CRAB, 370}, {item::INSECT_ID_FRUIT_BEETLE, 570},
            {item::INSECT_ID_SCARAB_BEETLE, 580}, {item::INSECT_ID_MIYAMA_STAG, 630}, {item::INSECT_ID_SAW_STAG, 680},
            {item::INSECT_ID_GIANT_STAG, 700}, {item::INSECT_ID_RAINBOW_STAG, 710},
            {item::INSECT_ID_CYCLOMMATUS_STAG, 720}, {item::INSECT_ID_GOLDEN_STAG, 730},
            {item::INSECT_ID_HORNED_DYNASTID, 830}, {item::INSECT_ID_HORNED_ATLAS, 845},
            {item::INSECT_ID_HORNED_ELEPHANT, 860}, {item::INSECT_ID_HORNED_HERCULES, 865},
            {item::INSECT_ID_GOLIATH_BEETLE, 875}, {item::INSECT_ID_NUM, 1000},
        },
        // 0, period 2
        {
            {item::INSECT_ID_TIGER_BUTTERFLY, 150}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 200},
            {item::INSECT_ID_MONARCH_BUTTERFLY, 250}, {item::INSECT_ID_AGRIAS_BUTTERFLY, 300},
            {item::INSECT_ID_BIRDWING_BUTTERFLY, 320}, {item::INSECT_ID_LONG_LOCUST, 370},
            {item::INSECT_ID_MIGRATORY_LOCUST, 410}, {item::INSECT_ID_MANTIS, 450},
            {item::INSECT_ID_ORCHID_MANTIS, 490}, {item::INSECT_ID_DARNER_DRAGONFLY, 560},
            {item::INSECT_ID_BANDED_DRAGONFLY, 600}, {item::INSECT_ID_SNAIL, 620}, {item::INSECT_ID_GRASSHOPPER, 670},
            {item::INSECT_ID_LONGHORN_BEETLE, 690}, {item::INSECT_ID_WHARF_ROACH, 740},
            {item::INSECT_ID_FRUIT_BEETLE, 910}, {item::INSECT_ID_JEWEL_BEETLE, 950},
            {item::INSECT_ID_MIYAMA_STAG, 980}, {item::INSECT_ID_SAW_STAG, 1000},
        },
        // 0, period 3
        {
            {item::INSECT_ID_TIGER_BUTTERFLY, 110}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 190},
            {item::INSECT_ID_MONARCH_BUTTERFLY, 220}, {item::INSECT_ID_AGRIAS_BUTTERFLY, 250},
            {item::INSECT_ID_LONG_LOCUST, 310}, {item::INSECT_ID_MIGRATORY_LOCUST, 350}, {item::INSECT_ID_MANTIS, 380},
            {item::INSECT_ID_ORCHID_MANTIS, 410}, {item::INSECT_ID_LANTERN_FLY, 420},
            {item::INSECT_ID_DARNER_DRAGONFLY, 520}, {item::INSECT_ID_BANDED_DRAGONFLY, 540},
            {item::INSECT_ID_SNAIL, 560}, {item::INSECT_ID_GRASSHOPPER, 660}, {item::INSECT_ID_LONGHORN_BEETLE, 680},
            {item::INSECT_ID_TIGER_BEETLE, 700}, {item::INSECT_ID_WHARF_ROACH, 750},
            {item::INSECT_ID_FRUIT_BEETLE, 910}, {item::INSECT_ID_JEWEL_BEETLE, 970},
            {item::INSECT_ID_MIYAMA_STAG, 990}, {item::INSECT_ID_SAW_STAG, 1000},
        },
        // 0, period 4
        {
            {item::INSECT_ID_LONG_LOCUST, 40}, {item::INSECT_ID_MIGRATORY_LOCUST, 80},
            {item::INSECT_ID_LANTERN_FLY, 100}, {item::INSECT_ID_PETALTAIL_DRAGONFLY, 120},
            {item::INSECT_ID_SNAIL, 160}, {item::INSECT_ID_WALKING_STICK, 260}, {item::INSECT_ID_LONGHORN_BEETLE, 290},
            {item::INSECT_ID_TIGER_BEETLE, 320}, {item::INSECT_ID_WHARF_ROACH, 370},
            {item::INSECT_ID_FRUIT_BEETLE, 570}, {item::INSECT_ID_MIYAMA_STAG, 600}, {item::INSECT_ID_SAW_STAG, 620},
            {item::INSECT_ID_RAINBOW_STAG, 630}, {item::INSECT_ID_CYCLOMMATUS_STAG, 640},
            {item::INSECT_ID_GOLDEN_STAG, 650}, {item::INSECT_ID_HORNED_DYNASTID, 800},
            {item::INSECT_ID_HORNED_ATLAS, 805}, {item::INSECT_ID_HORNED_ELEPHANT, 810},
            {item::INSECT_ID_HORNED_HERCULES, 815}, {item::INSECT_ID_GOLIATH_BEETLE, 820}, {item::INSECT_ID_NUM, 1000},
        },
        // 0, period 5
        {
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 30}, {item::INSECT_ID_OAK_SILK_MOTH, 40},
            {item::INSECT_ID_LANTERN_FLY, 50}, {item::INSECT_ID_SNAIL, 110}, {item::INSECT_ID_TIGER_BEETLE, 140},
            {item::INSECT_ID_WHARF_ROACH, 190}, {item::INSECT_ID_HERMIT_CRAB, 220}, {item::INSECT_ID_FRUIT_BEETLE, 420},
            {item::INSECT_ID_MIYAMA_STAG, 460}, {item::INSECT_ID_SAW_STAG, 490}, {item::INSECT_ID_RAINBOW_STAG, 505},
            {item::INSECT_ID_CYCLOMMATUS_STAG, 520}, {item::INSECT_ID_GOLDEN_STAG, 530},
            {item::INSECT_ID_HORNED_DYNASTID, 730}, {item::INSECT_ID_HORNED_ATLAS, 745},
            {item::INSECT_ID_HORNED_ELEPHANT, 760}, {item::INSECT_ID_HORNED_HERCULES, 765},
            {item::INSECT_ID_GOLIATH_BEETLE, 775}, {item::INSECT_ID_PILL_BUG, 855}, {item::INSECT_ID_NUM, 1000},
        },
    },
    {
        // 1, period 0
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 200}, {item::INSECT_ID_YELLOW_BUTTERFLY, 400},
            {item::INSECT_ID_TIGER_BUTTERFLY, 600}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 700},
            {item::INSECT_ID_MONARCH_BUTTERFLY, 800}, {item::INSECT_ID_EMPEROR_BUTTERFLY, 900},
            {item::INSECT_ID_AGRIAS_BUTTERFLY, 980}, {item::INSECT_ID_RAJA_B_BUTTERFLY, 995},
            {item::INSECT_ID_BIRDWING_BUTTERFLY, 1000},
        },
        // 1, period 1
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 200}, {item::INSECT_ID_YELLOW_BUTTERFLY, 400},
            {item::INSECT_ID_TIGER_BUTTERFLY, 600}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 700},
            {item::INSECT_ID_MONARCH_BUTTERFLY, 800}, {item::INSECT_ID_EMPEROR_BUTTERFLY, 900},
            {item::INSECT_ID_AGRIAS_BUTTERFLY, 980}, {item::INSECT_ID_RAJA_B_BUTTERFLY, 995},
            {item::INSECT_ID_BIRDWING_BUTTERFLY, 1000},
        },
        // 1, period 2
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 200}, {item::INSECT_ID_YELLOW_BUTTERFLY, 400},
            {item::INSECT_ID_TIGER_BUTTERFLY, 600}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 700},
            {item::INSECT_ID_MONARCH_BUTTERFLY, 800}, {item::INSECT_ID_EMPEROR_BUTTERFLY, 900},
            {item::INSECT_ID_AGRIAS_BUTTERFLY, 980}, {item::INSECT_ID_RAJA_B_BUTTERFLY, 995},
            {item::INSECT_ID_BIRDWING_BUTTERFLY, 1000},
        },
        // 1, period 3
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 200}, {item::INSECT_ID_YELLOW_BUTTERFLY, 400},
            {item::INSECT_ID_TIGER_BUTTERFLY, 600}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 700},
            {item::INSECT_ID_MONARCH_BUTTERFLY, 800}, {item::INSECT_ID_EMPEROR_BUTTERFLY, 900},
            {item::INSECT_ID_AGRIAS_BUTTERFLY, 980}, {item::INSECT_ID_RAJA_B_BUTTERFLY, 995},
            {item::INSECT_ID_BIRDWING_BUTTERFLY, 1000},
        },
        // 1, period 4
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 200}, {item::INSECT_ID_YELLOW_BUTTERFLY, 400},
            {item::INSECT_ID_TIGER_BUTTERFLY, 600}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 700},
            {item::INSECT_ID_MONARCH_BUTTERFLY, 800}, {item::INSECT_ID_EMPEROR_BUTTERFLY, 900},
            {item::INSECT_ID_AGRIAS_BUTTERFLY, 980}, {item::INSECT_ID_RAJA_B_BUTTERFLY, 995},
            {item::INSECT_ID_BIRDWING_BUTTERFLY, 1000},
        },
        // 1, period 5
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 200}, {item::INSECT_ID_YELLOW_BUTTERFLY, 400},
            {item::INSECT_ID_TIGER_BUTTERFLY, 600}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 700},
            {item::INSECT_ID_MONARCH_BUTTERFLY, 800}, {item::INSECT_ID_EMPEROR_BUTTERFLY, 900},
            {item::INSECT_ID_AGRIAS_BUTTERFLY, 980}, {item::INSECT_ID_RAJA_B_BUTTERFLY, 995},
            {item::INSECT_ID_BIRDWING_BUTTERFLY, 1000},
        },
    },
    {
        // 2, period 0
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 10}, {item::INSECT_ID_YELLOW_BUTTERFLY, 20},
            {item::INSECT_ID_LONG_LOCUST, 50}, {item::INSECT_ID_MIGRATORY_LOCUST, 55}, {item::INSECT_ID_MANTIS, 75},
            {item::INSECT_ID_BROWN_CICADA, 95}, {item::INSECT_ID_ROBUST_CICADA, 115},
            {item::INSECT_ID_GIANT_CICADA, 135}, {item::INSECT_ID_WALKER_CICADA, 165},
            {item::INSECT_ID_DARNER_DRAGONFLY, 195}, {item::INSECT_ID_BANDED_DRAGONFLY, 205},
            {item::INSECT_ID_MIYAMA_STAG, 355}, {item::INSECT_ID_SAW_STAG, 435}, {item::INSECT_ID_GIANT_STAG, 520},
            {item::INSECT_ID_RAINBOW_STAG, 570}, {item::INSECT_ID_CYCLOMMATUS_STAG, 620},
            {item::INSECT_ID_GOLDEN_STAG, 680}, {item::INSECT_ID_HORNED_DYNASTID, 830},
            {item::INSECT_ID_HORNED_ATLAS, 910}, {item::INSECT_ID_HORNED_ELEPHANT, 960},
            {item::INSECT_ID_HORNED_HERCULES, 1000},
        },
        // 2, period 1
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 10}, {item::INSECT_ID_YELLOW_BUTTERFLY, 20},
            {item::INSECT_ID_LONG_LOCUST, 50}, {item::INSECT_ID_MIGRATORY_LOCUST, 55}, {item::INSECT_ID_MANTIS, 75},
            {item::INSECT_ID_BROWN_CICADA, 95}, {item::INSECT_ID_ROBUST_CICADA, 115},
            {item::INSECT_ID_GIANT_CICADA, 135}, {item::INSECT_ID_WALKER_CICADA, 165},
            {item::INSECT_ID_DARNER_DRAGONFLY, 195}, {item::INSECT_ID_BANDED_DRAGONFLY, 205},
            {item::INSECT_ID_MIYAMA_STAG, 355}, {item::INSECT_ID_SAW_STAG, 435}, {item::INSECT_ID_GIANT_STAG, 520},
            {item::INSECT_ID_RAINBOW_STAG, 570}, {item::INSECT_ID_CYCLOMMATUS_STAG, 620},
            {item::INSECT_ID_GOLDEN_STAG, 680}, {item::INSECT_ID_HORNED_DYNASTID, 830},
            {item::INSECT_ID_HORNED_ATLAS, 910}, {item::INSECT_ID_HORNED_ELEPHANT, 960},
            {item::INSECT_ID_HORNED_HERCULES, 1000},
        },
        // 2, period 2
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 10}, {item::INSECT_ID_YELLOW_BUTTERFLY, 20},
            {item::INSECT_ID_LONG_LOCUST, 50}, {item::INSECT_ID_MIGRATORY_LOCUST, 55}, {item::INSECT_ID_MANTIS, 75},
            {item::INSECT_ID_BROWN_CICADA, 95}, {item::INSECT_ID_ROBUST_CICADA, 115},
            {item::INSECT_ID_GIANT_CICADA, 135}, {item::INSECT_ID_WALKER_CICADA, 165},
            {item::INSECT_ID_DARNER_DRAGONFLY, 195}, {item::INSECT_ID_BANDED_DRAGONFLY, 205},
            {item::INSECT_ID_MIYAMA_STAG, 355}, {item::INSECT_ID_SAW_STAG, 435}, {item::INSECT_ID_GIANT_STAG, 520},
            {item::INSECT_ID_RAINBOW_STAG, 570}, {item::INSECT_ID_CYCLOMMATUS_STAG, 620},
            {item::INSECT_ID_GOLDEN_STAG, 680}, {item::INSECT_ID_HORNED_DYNASTID, 830},
            {item::INSECT_ID_HORNED_ATLAS, 910}, {item::INSECT_ID_HORNED_ELEPHANT, 960},
            {item::INSECT_ID_HORNED_HERCULES, 1000},
        },
        // 2, period 3
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 10}, {item::INSECT_ID_YELLOW_BUTTERFLY, 20},
            {item::INSECT_ID_LONG_LOCUST, 50}, {item::INSECT_ID_MIGRATORY_LOCUST, 55}, {item::INSECT_ID_MANTIS, 75},
            {item::INSECT_ID_BROWN_CICADA, 95}, {item::INSECT_ID_ROBUST_CICADA, 115},
            {item::INSECT_ID_GIANT_CICADA, 135}, {item::INSECT_ID_WALKER_CICADA, 165},
            {item::INSECT_ID_DARNER_DRAGONFLY, 195}, {item::INSECT_ID_BANDED_DRAGONFLY, 205},
            {item::INSECT_ID_MIYAMA_STAG, 355}, {item::INSECT_ID_SAW_STAG, 435}, {item::INSECT_ID_GIANT_STAG, 520},
            {item::INSECT_ID_RAINBOW_STAG, 570}, {item::INSECT_ID_CYCLOMMATUS_STAG, 620},
            {item::INSECT_ID_GOLDEN_STAG, 680}, {item::INSECT_ID_HORNED_DYNASTID, 830},
            {item::INSECT_ID_HORNED_ATLAS, 910}, {item::INSECT_ID_HORNED_ELEPHANT, 960},
            {item::INSECT_ID_HORNED_HERCULES, 1000},
        },
        // 2, period 4
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 10}, {item::INSECT_ID_YELLOW_BUTTERFLY, 20},
            {item::INSECT_ID_LONG_LOCUST, 50}, {item::INSECT_ID_MIGRATORY_LOCUST, 55}, {item::INSECT_ID_MANTIS, 75},
            {item::INSECT_ID_BROWN_CICADA, 95}, {item::INSECT_ID_ROBUST_CICADA, 115},
            {item::INSECT_ID_GIANT_CICADA, 135}, {item::INSECT_ID_WALKER_CICADA, 165},
            {item::INSECT_ID_DARNER_DRAGONFLY, 195}, {item::INSECT_ID_BANDED_DRAGONFLY, 205},
            {item::INSECT_ID_MIYAMA_STAG, 355}, {item::INSECT_ID_SAW_STAG, 435}, {item::INSECT_ID_GIANT_STAG, 520},
            {item::INSECT_ID_RAINBOW_STAG, 570}, {item::INSECT_ID_CYCLOMMATUS_STAG, 620},
            {item::INSECT_ID_GOLDEN_STAG, 680}, {item::INSECT_ID_HORNED_DYNASTID, 830},
            {item::INSECT_ID_HORNED_ATLAS, 910}, {item::INSECT_ID_HORNED_ELEPHANT, 960},
            {item::INSECT_ID_HORNED_HERCULES, 1000},
        },
        // 2, period 5
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 10}, {item::INSECT_ID_YELLOW_BUTTERFLY, 20},
            {item::INSECT_ID_LONG_LOCUST, 50}, {item::INSECT_ID_MIGRATORY_LOCUST, 55}, {item::INSECT_ID_MANTIS, 75},
            {item::INSECT_ID_BROWN_CICADA, 95}, {item::INSECT_ID_ROBUST_CICADA, 115},
            {item::INSECT_ID_GIANT_CICADA, 135}, {item::INSECT_ID_WALKER_CICADA, 165},
            {item::INSECT_ID_DARNER_DRAGONFLY, 195}, {item::INSECT_ID_BANDED_DRAGONFLY, 205},
            {item::INSECT_ID_MIYAMA_STAG, 355}, {item::INSECT_ID_SAW_STAG, 435}, {item::INSECT_ID_GIANT_STAG, 520},
            {item::INSECT_ID_RAINBOW_STAG, 570}, {item::INSECT_ID_CYCLOMMATUS_STAG, 620},
            {item::INSECT_ID_GOLDEN_STAG, 680}, {item::INSECT_ID_HORNED_DYNASTID, 830},
            {item::INSECT_ID_HORNED_ATLAS, 910}, {item::INSECT_ID_HORNED_ELEPHANT, 960},
            {item::INSECT_ID_HORNED_HERCULES, 1000},
        },
    },
    {
        // 3, period 0
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 5}, {item::INSECT_ID_YELLOW_BUTTERFLY, 10},
            {item::INSECT_ID_AGRIAS_BUTTERFLY, 15}, {item::INSECT_ID_RAJA_B_BUTTERFLY, 20},
            {item::INSECT_ID_LONG_LOCUST, 25}, {item::INSECT_ID_MIGRATORY_LOCUST, 27}, {item::INSECT_ID_MANTIS, 32},
            {item::INSECT_ID_BROWN_CICADA, 37}, {item::INSECT_ID_ROBUST_CICADA, 39}, {item::INSECT_ID_GIANT_CICADA, 42},
            {item::INSECT_ID_WALKER_CICADA, 44}, {item::INSECT_ID_RED_DRAGONFLY, 424},
            {item::INSECT_ID_DARNER_DRAGONFLY, 774}, {item::INSECT_ID_BANDED_DRAGONFLY, 904},
            {item::INSECT_ID_PETALTAIL_DRAGONFLY, 954}, {item::INSECT_ID_GRASSHOPPER, 959},
            {item::INSECT_ID_LONGHORN_BEETLE, 964}, {item::INSECT_ID_FRUIT_BEETLE, 969},
            {item::INSECT_ID_JEWEL_BEETLE, 974}, {item::INSECT_ID_MIYAMA_STAG, 979}, {item::INSECT_ID_SAW_STAG, 984},
            {item::INSECT_ID_GIANT_STAG, 989}, {item::INSECT_ID_RAINBOW_STAG, 991},
            {item::INSECT_ID_HORNED_DYNASTID, 994}, {item::INSECT_ID_HORNED_ATLAS, 996},
            {item::INSECT_ID_HORNED_ELEPHANT, 998}, {item::INSECT_ID_HORNED_HERCULES, 1000},
        },
        // 3, period 1
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 5}, {item::INSECT_ID_YELLOW_BUTTERFLY, 10},
            {item::INSECT_ID_AGRIAS_BUTTERFLY, 15}, {item::INSECT_ID_RAJA_B_BUTTERFLY, 20},
            {item::INSECT_ID_LONG_LOCUST, 25}, {item::INSECT_ID_MIGRATORY_LOCUST, 27}, {item::INSECT_ID_MANTIS, 32},
            {item::INSECT_ID_BROWN_CICADA, 37}, {item::INSECT_ID_ROBUST_CICADA, 39}, {item::INSECT_ID_GIANT_CICADA, 42},
            {item::INSECT_ID_WALKER_CICADA, 44}, {item::INSECT_ID_RED_DRAGONFLY, 424},
            {item::INSECT_ID_DARNER_DRAGONFLY, 774}, {item::INSECT_ID_BANDED_DRAGONFLY, 904},
            {item::INSECT_ID_PETALTAIL_DRAGONFLY, 954}, {item::INSECT_ID_GRASSHOPPER, 959},
            {item::INSECT_ID_LONGHORN_BEETLE, 964}, {item::INSECT_ID_FRUIT_BEETLE, 969},
            {item::INSECT_ID_JEWEL_BEETLE, 974}, {item::INSECT_ID_MIYAMA_STAG, 979}, {item::INSECT_ID_SAW_STAG, 984},
            {item::INSECT_ID_GIANT_STAG, 989}, {item::INSECT_ID_RAINBOW_STAG, 991},
            {item::INSECT_ID_HORNED_DYNASTID, 994}, {item::INSECT_ID_HORNED_ATLAS, 996},
            {item::INSECT_ID_HORNED_ELEPHANT, 998}, {item::INSECT_ID_HORNED_HERCULES, 1000},
        },
        // 3, period 2
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 5}, {item::INSECT_ID_YELLOW_BUTTERFLY, 10},
            {item::INSECT_ID_AGRIAS_BUTTERFLY, 15}, {item::INSECT_ID_RAJA_B_BUTTERFLY, 20},
            {item::INSECT_ID_LONG_LOCUST, 25}, {item::INSECT_ID_MIGRATORY_LOCUST, 27}, {item::INSECT_ID_MANTIS, 32},
            {item::INSECT_ID_BROWN_CICADA, 37}, {item::INSECT_ID_ROBUST_CICADA, 39}, {item::INSECT_ID_GIANT_CICADA, 42},
            {item::INSECT_ID_WALKER_CICADA, 44}, {item::INSECT_ID_RED_DRAGONFLY, 424},
            {item::INSECT_ID_DARNER_DRAGONFLY, 774}, {item::INSECT_ID_BANDED_DRAGONFLY, 904},
            {item::INSECT_ID_PETALTAIL_DRAGONFLY, 954}, {item::INSECT_ID_GRASSHOPPER, 959},
            {item::INSECT_ID_LONGHORN_BEETLE, 964}, {item::INSECT_ID_FRUIT_BEETLE, 969},
            {item::INSECT_ID_JEWEL_BEETLE, 974}, {item::INSECT_ID_MIYAMA_STAG, 979}, {item::INSECT_ID_SAW_STAG, 984},
            {item::INSECT_ID_GIANT_STAG, 989}, {item::INSECT_ID_RAINBOW_STAG, 991},
            {item::INSECT_ID_HORNED_DYNASTID, 994}, {item::INSECT_ID_HORNED_ATLAS, 996},
            {item::INSECT_ID_HORNED_ELEPHANT, 998}, {item::INSECT_ID_HORNED_HERCULES, 1000},
        },
        // 3, period 3
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 5}, {item::INSECT_ID_YELLOW_BUTTERFLY, 10},
            {item::INSECT_ID_AGRIAS_BUTTERFLY, 15}, {item::INSECT_ID_RAJA_B_BUTTERFLY, 20},
            {item::INSECT_ID_LONG_LOCUST, 25}, {item::INSECT_ID_MIGRATORY_LOCUST, 27}, {item::INSECT_ID_MANTIS, 32},
            {item::INSECT_ID_BROWN_CICADA, 37}, {item::INSECT_ID_ROBUST_CICADA, 39}, {item::INSECT_ID_GIANT_CICADA, 42},
            {item::INSECT_ID_WALKER_CICADA, 44}, {item::INSECT_ID_RED_DRAGONFLY, 424},
            {item::INSECT_ID_DARNER_DRAGONFLY, 774}, {item::INSECT_ID_BANDED_DRAGONFLY, 904},
            {item::INSECT_ID_PETALTAIL_DRAGONFLY, 954}, {item::INSECT_ID_GRASSHOPPER, 959},
            {item::INSECT_ID_LONGHORN_BEETLE, 964}, {item::INSECT_ID_FRUIT_BEETLE, 969},
            {item::INSECT_ID_JEWEL_BEETLE, 974}, {item::INSECT_ID_MIYAMA_STAG, 979}, {item::INSECT_ID_SAW_STAG, 984},
            {item::INSECT_ID_GIANT_STAG, 989}, {item::INSECT_ID_RAINBOW_STAG, 991},
            {item::INSECT_ID_HORNED_DYNASTID, 994}, {item::INSECT_ID_HORNED_ATLAS, 996},
            {item::INSECT_ID_HORNED_ELEPHANT, 998}, {item::INSECT_ID_HORNED_HERCULES, 1000},
        },
        // 3, period 4
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 5}, {item::INSECT_ID_YELLOW_BUTTERFLY, 10},
            {item::INSECT_ID_AGRIAS_BUTTERFLY, 15}, {item::INSECT_ID_RAJA_B_BUTTERFLY, 20},
            {item::INSECT_ID_LONG_LOCUST, 25}, {item::INSECT_ID_MIGRATORY_LOCUST, 27}, {item::INSECT_ID_MANTIS, 32},
            {item::INSECT_ID_BROWN_CICADA, 37}, {item::INSECT_ID_ROBUST_CICADA, 39}, {item::INSECT_ID_GIANT_CICADA, 42},
            {item::INSECT_ID_WALKER_CICADA, 44}, {item::INSECT_ID_RED_DRAGONFLY, 424},
            {item::INSECT_ID_DARNER_DRAGONFLY, 774}, {item::INSECT_ID_BANDED_DRAGONFLY, 904},
            {item::INSECT_ID_PETALTAIL_DRAGONFLY, 954}, {item::INSECT_ID_GRASSHOPPER, 959},
            {item::INSECT_ID_LONGHORN_BEETLE, 964}, {item::INSECT_ID_FRUIT_BEETLE, 969},
            {item::INSECT_ID_JEWEL_BEETLE, 974}, {item::INSECT_ID_MIYAMA_STAG, 979}, {item::INSECT_ID_SAW_STAG, 984},
            {item::INSECT_ID_GIANT_STAG, 989}, {item::INSECT_ID_RAINBOW_STAG, 991},
            {item::INSECT_ID_HORNED_DYNASTID, 994}, {item::INSECT_ID_HORNED_ATLAS, 996},
            {item::INSECT_ID_HORNED_ELEPHANT, 998}, {item::INSECT_ID_HORNED_HERCULES, 1000},
        },
        // 3, period 5
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 5}, {item::INSECT_ID_YELLOW_BUTTERFLY, 10},
            {item::INSECT_ID_AGRIAS_BUTTERFLY, 15}, {item::INSECT_ID_RAJA_B_BUTTERFLY, 20},
            {item::INSECT_ID_LONG_LOCUST, 25}, {item::INSECT_ID_MIGRATORY_LOCUST, 27}, {item::INSECT_ID_MANTIS, 32},
            {item::INSECT_ID_BROWN_CICADA, 37}, {item::INSECT_ID_ROBUST_CICADA, 39}, {item::INSECT_ID_GIANT_CICADA, 42},
            {item::INSECT_ID_WALKER_CICADA, 44}, {item::INSECT_ID_RED_DRAGONFLY, 424},
            {item::INSECT_ID_DARNER_DRAGONFLY, 774}, {item::INSECT_ID_BANDED_DRAGONFLY, 904},
            {item::INSECT_ID_PETALTAIL_DRAGONFLY, 954}, {item::INSECT_ID_GRASSHOPPER, 959},
            {item::INSECT_ID_LONGHORN_BEETLE, 964}, {item::INSECT_ID_FRUIT_BEETLE, 969},
            {item::INSECT_ID_JEWEL_BEETLE, 974}, {item::INSECT_ID_MIYAMA_STAG, 979}, {item::INSECT_ID_SAW_STAG, 984},
            {item::INSECT_ID_GIANT_STAG, 989}, {item::INSECT_ID_RAINBOW_STAG, 991},
            {item::INSECT_ID_HORNED_DYNASTID, 994}, {item::INSECT_ID_HORNED_ATLAS, 996},
            {item::INSECT_ID_HORNED_ELEPHANT, 998}, {item::INSECT_ID_HORNED_HERCULES, 1000},
        },
    },
    {
        // 4, period 0
        {
            {item::INSECT_ID_RED_DRAGONFLY, 80}, {item::INSECT_ID_CRICKET, 430}, {item::INSECT_ID_BELL_CRICKET, 720},
            {item::INSECT_ID_GRASSHOPPER, 1000},
        },
        // 4, period 1
        {
            {item::INSECT_ID_RED_DRAGONFLY, 80}, {item::INSECT_ID_CRICKET, 430}, {item::INSECT_ID_BELL_CRICKET, 720},
            {item::INSECT_ID_GRASSHOPPER, 1000},
        },
        // 4, period 2
        {
            {item::INSECT_ID_RED_DRAGONFLY, 80}, {item::INSECT_ID_CRICKET, 430}, {item::INSECT_ID_BELL_CRICKET, 720},
            {item::INSECT_ID_GRASSHOPPER, 1000},
        },
        // 4, period 3
        {
            {item::INSECT_ID_RED_DRAGONFLY, 80}, {item::INSECT_ID_CRICKET, 430}, {item::INSECT_ID_BELL_CRICKET, 720},
            {item::INSECT_ID_GRASSHOPPER, 1000},
        },
        // 4, period 4
        {
            {item::INSECT_ID_RED_DRAGONFLY, 80}, {item::INSECT_ID_CRICKET, 430}, {item::INSECT_ID_BELL_CRICKET, 720},
            {item::INSECT_ID_GRASSHOPPER, 1000},
        },
        // 4, period 5
        {
            {item::INSECT_ID_RED_DRAGONFLY, 80}, {item::INSECT_ID_CRICKET, 430}, {item::INSECT_ID_BELL_CRICKET, 720},
            {item::INSECT_ID_GRASSHOPPER, 1000},
        },
    },
    {
        // 5, period 0
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 10}, {item::INSECT_ID_YELLOW_BUTTERFLY, 20},
            {item::INSECT_ID_LONG_LOCUST, 50}, {item::INSECT_ID_BROWN_CICADA, 300},
            {item::INSECT_ID_ROBUST_CICADA, 480}, {item::INSECT_ID_GIANT_CICADA, 660},
            {item::INSECT_ID_WALKER_CICADA, 840}, {item::INSECT_ID_EVENING_CICADA, 970},
            {item::INSECT_ID_DARNER_DRAGONFLY, 980}, {item::INSECT_ID_SAW_STAG, 990},
            {item::INSECT_ID_HORNED_DYNASTID, 1000},
        },
        // 5, period 1
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 10}, {item::INSECT_ID_YELLOW_BUTTERFLY, 20},
            {item::INSECT_ID_LONG_LOCUST, 50}, {item::INSECT_ID_BROWN_CICADA, 300},
            {item::INSECT_ID_ROBUST_CICADA, 480}, {item::INSECT_ID_GIANT_CICADA, 660},
            {item::INSECT_ID_WALKER_CICADA, 840}, {item::INSECT_ID_EVENING_CICADA, 970},
            {item::INSECT_ID_DARNER_DRAGONFLY, 980}, {item::INSECT_ID_SAW_STAG, 990},
            {item::INSECT_ID_HORNED_DYNASTID, 1000},
        },
        // 5, period 2
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 10}, {item::INSECT_ID_YELLOW_BUTTERFLY, 20},
            {item::INSECT_ID_LONG_LOCUST, 50}, {item::INSECT_ID_BROWN_CICADA, 300},
            {item::INSECT_ID_ROBUST_CICADA, 480}, {item::INSECT_ID_GIANT_CICADA, 660},
            {item::INSECT_ID_WALKER_CICADA, 840}, {item::INSECT_ID_EVENING_CICADA, 970},
            {item::INSECT_ID_DARNER_DRAGONFLY, 980}, {item::INSECT_ID_SAW_STAG, 990},
            {item::INSECT_ID_HORNED_DYNASTID, 1000},
        },
        // 5, period 3
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 10}, {item::INSECT_ID_YELLOW_BUTTERFLY, 20},
            {item::INSECT_ID_LONG_LOCUST, 50}, {item::INSECT_ID_BROWN_CICADA, 300},
            {item::INSECT_ID_ROBUST_CICADA, 480}, {item::INSECT_ID_GIANT_CICADA, 660},
            {item::INSECT_ID_WALKER_CICADA, 840}, {item::INSECT_ID_EVENING_CICADA, 970},
            {item::INSECT_ID_DARNER_DRAGONFLY, 980}, {item::INSECT_ID_SAW_STAG, 990},
            {item::INSECT_ID_HORNED_DYNASTID, 1000},
        },
        // 5, period 4
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 10}, {item::INSECT_ID_YELLOW_BUTTERFLY, 20},
            {item::INSECT_ID_LONG_LOCUST, 50}, {item::INSECT_ID_BROWN_CICADA, 300},
            {item::INSECT_ID_ROBUST_CICADA, 480}, {item::INSECT_ID_GIANT_CICADA, 660},
            {item::INSECT_ID_WALKER_CICADA, 840}, {item::INSECT_ID_EVENING_CICADA, 970},
            {item::INSECT_ID_DARNER_DRAGONFLY, 980}, {item::INSECT_ID_SAW_STAG, 990},
            {item::INSECT_ID_HORNED_DYNASTID, 1000},
        },
        // 5, period 5
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 10}, {item::INSECT_ID_YELLOW_BUTTERFLY, 20},
            {item::INSECT_ID_LONG_LOCUST, 50}, {item::INSECT_ID_BROWN_CICADA, 300},
            {item::INSECT_ID_ROBUST_CICADA, 480}, {item::INSECT_ID_GIANT_CICADA, 660},
            {item::INSECT_ID_WALKER_CICADA, 840}, {item::INSECT_ID_EVENING_CICADA, 970},
            {item::INSECT_ID_DARNER_DRAGONFLY, 980}, {item::INSECT_ID_SAW_STAG, 990},
            {item::INSECT_ID_HORNED_DYNASTID, 1000},
        },
    },
    {
        // 6, period 0
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 10}, {item::INSECT_ID_YELLOW_BUTTERFLY, 20},
            {item::INSECT_ID_LONG_LOCUST, 520}, {item::INSECT_ID_MIGRATORY_LOCUST, 920},
            {item::INSECT_ID_BROWN_CICADA, 940}, {item::INSECT_ID_ROBUST_CICADA, 960},
            {item::INSECT_ID_WALKER_CICADA, 970}, {item::INSECT_ID_DARNER_DRAGONFLY, 980},
            {item::INSECT_ID_SAW_STAG, 990}, {item::INSECT_ID_HORNED_DYNASTID, 1000},
        },
        // 6, period 1
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 10}, {item::INSECT_ID_YELLOW_BUTTERFLY, 20},
            {item::INSECT_ID_LONG_LOCUST, 520}, {item::INSECT_ID_MIGRATORY_LOCUST, 920},
            {item::INSECT_ID_BROWN_CICADA, 940}, {item::INSECT_ID_ROBUST_CICADA, 960},
            {item::INSECT_ID_WALKER_CICADA, 970}, {item::INSECT_ID_DARNER_DRAGONFLY, 980},
            {item::INSECT_ID_SAW_STAG, 990}, {item::INSECT_ID_HORNED_DYNASTID, 1000},
        },
        // 6, period 2
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 10}, {item::INSECT_ID_YELLOW_BUTTERFLY, 20},
            {item::INSECT_ID_LONG_LOCUST, 520}, {item::INSECT_ID_MIGRATORY_LOCUST, 920},
            {item::INSECT_ID_BROWN_CICADA, 940}, {item::INSECT_ID_ROBUST_CICADA, 960},
            {item::INSECT_ID_WALKER_CICADA, 970}, {item::INSECT_ID_DARNER_DRAGONFLY, 980},
            {item::INSECT_ID_SAW_STAG, 990}, {item::INSECT_ID_HORNED_DYNASTID, 1000},
        },
        // 6, period 3
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 10}, {item::INSECT_ID_YELLOW_BUTTERFLY, 20},
            {item::INSECT_ID_LONG_LOCUST, 520}, {item::INSECT_ID_MIGRATORY_LOCUST, 920},
            {item::INSECT_ID_BROWN_CICADA, 940}, {item::INSECT_ID_ROBUST_CICADA, 960},
            {item::INSECT_ID_WALKER_CICADA, 970}, {item::INSECT_ID_DARNER_DRAGONFLY, 980},
            {item::INSECT_ID_SAW_STAG, 990}, {item::INSECT_ID_HORNED_DYNASTID, 1000},
        },
        // 6, period 4
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 10}, {item::INSECT_ID_YELLOW_BUTTERFLY, 20},
            {item::INSECT_ID_LONG_LOCUST, 520}, {item::INSECT_ID_MIGRATORY_LOCUST, 920},
            {item::INSECT_ID_BROWN_CICADA, 940}, {item::INSECT_ID_ROBUST_CICADA, 960},
            {item::INSECT_ID_WALKER_CICADA, 970}, {item::INSECT_ID_DARNER_DRAGONFLY, 980},
            {item::INSECT_ID_SAW_STAG, 990}, {item::INSECT_ID_HORNED_DYNASTID, 1000},
        },
        // 6, period 5
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 10}, {item::INSECT_ID_YELLOW_BUTTERFLY, 20},
            {item::INSECT_ID_LONG_LOCUST, 520}, {item::INSECT_ID_MIGRATORY_LOCUST, 920},
            {item::INSECT_ID_BROWN_CICADA, 940}, {item::INSECT_ID_ROBUST_CICADA, 960},
            {item::INSECT_ID_WALKER_CICADA, 970}, {item::INSECT_ID_DARNER_DRAGONFLY, 980},
            {item::INSECT_ID_SAW_STAG, 990}, {item::INSECT_ID_HORNED_DYNASTID, 1000},
        },
    },
    {
        // 7, period 0
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 30}, {item::INSECT_ID_YELLOW_BUTTERFLY, 60},
            {item::INSECT_ID_TIGER_BUTTERFLY, 70}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 75},
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 155}, {item::INSECT_ID_AGRIAS_BUTTERFLY, 215},
            {item::INSECT_ID_RAJA_B_BUTTERFLY, 265}, {item::INSECT_ID_BIRDWING_BUTTERFLY, 315},
            {item::INSECT_ID_LONG_LOCUST, 345}, {item::INSECT_ID_MIGRATORY_LOCUST, 365},
            {item::INSECT_ID_ORCHID_MANTIS, 385}, {item::INSECT_ID_LANTERN_FLY, 415},
            {item::INSECT_ID_BANDED_DRAGONFLY, 465}, {item::INSECT_ID_PETALTAIL_DRAGONFLY, 505},
            {item::INSECT_ID_WALKING_STICK, 535}, {item::INSECT_ID_VIOLIN_BEETLE, 545},
            {item::INSECT_ID_LONGHORN_BEETLE, 555}, {item::INSECT_ID_FRUIT_BEETLE, 590},
            {item::INSECT_ID_SCARAB_BEETLE, 650}, {item::INSECT_ID_JEWEL_BEETLE, 680},
            {item::INSECT_ID_MIYAMA_STAG, 710}, {item::INSECT_ID_SAW_STAG, 750}, {item::INSECT_ID_GIANT_STAG, 790},
            {item::INSECT_ID_RAINBOW_STAG, 820}, {item::INSECT_ID_CYCLOMMATUS_STAG, 840},
            {item::INSECT_ID_GOLDEN_STAG, 860}, {item::INSECT_ID_HORNED_DYNASTID, 880},
            {item::INSECT_ID_HORNED_ATLAS, 910}, {item::INSECT_ID_HORNED_ELEPHANT, 930},
            {item::INSECT_ID_HORNED_HERCULES, 950}, {item::INSECT_ID_GOLIATH_BEETLE, 1000},
        },
        // 7, period 1
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 30}, {item::INSECT_ID_YELLOW_BUTTERFLY, 60},
            {item::INSECT_ID_TIGER_BUTTERFLY, 70}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 75},
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 155}, {item::INSECT_ID_AGRIAS_BUTTERFLY, 215},
            {item::INSECT_ID_RAJA_B_BUTTERFLY, 265}, {item::INSECT_ID_BIRDWING_BUTTERFLY, 315},
            {item::INSECT_ID_LONG_LOCUST, 345}, {item::INSECT_ID_MIGRATORY_LOCUST, 365},
            {item::INSECT_ID_ORCHID_MANTIS, 385}, {item::INSECT_ID_LANTERN_FLY, 415},
            {item::INSECT_ID_BANDED_DRAGONFLY, 465}, {item::INSECT_ID_PETALTAIL_DRAGONFLY, 505},
            {item::INSECT_ID_WALKING_STICK, 535}, {item::INSECT_ID_VIOLIN_BEETLE, 545},
            {item::INSECT_ID_LONGHORN_BEETLE, 555}, {item::INSECT_ID_FRUIT_BEETLE, 590},
            {item::INSECT_ID_SCARAB_BEETLE, 650}, {item::INSECT_ID_JEWEL_BEETLE, 680},
            {item::INSECT_ID_MIYAMA_STAG, 710}, {item::INSECT_ID_SAW_STAG, 750}, {item::INSECT_ID_GIANT_STAG, 790},
            {item::INSECT_ID_RAINBOW_STAG, 820}, {item::INSECT_ID_CYCLOMMATUS_STAG, 840},
            {item::INSECT_ID_GOLDEN_STAG, 860}, {item::INSECT_ID_HORNED_DYNASTID, 880},
            {item::INSECT_ID_HORNED_ATLAS, 910}, {item::INSECT_ID_HORNED_ELEPHANT, 930},
            {item::INSECT_ID_HORNED_HERCULES, 950}, {item::INSECT_ID_GOLIATH_BEETLE, 1000},
        },
        // 7, period 2
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 30}, {item::INSECT_ID_YELLOW_BUTTERFLY, 60},
            {item::INSECT_ID_TIGER_BUTTERFLY, 70}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 75},
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 155}, {item::INSECT_ID_AGRIAS_BUTTERFLY, 215},
            {item::INSECT_ID_RAJA_B_BUTTERFLY, 265}, {item::INSECT_ID_BIRDWING_BUTTERFLY, 315},
            {item::INSECT_ID_LONG_LOCUST, 345}, {item::INSECT_ID_MIGRATORY_LOCUST, 365},
            {item::INSECT_ID_ORCHID_MANTIS, 385}, {item::INSECT_ID_LANTERN_FLY, 415},
            {item::INSECT_ID_BANDED_DRAGONFLY, 465}, {item::INSECT_ID_PETALTAIL_DRAGONFLY, 505},
            {item::INSECT_ID_WALKING_STICK, 535}, {item::INSECT_ID_VIOLIN_BEETLE, 545},
            {item::INSECT_ID_LONGHORN_BEETLE, 555}, {item::INSECT_ID_FRUIT_BEETLE, 590},
            {item::INSECT_ID_SCARAB_BEETLE, 650}, {item::INSECT_ID_JEWEL_BEETLE, 680},
            {item::INSECT_ID_MIYAMA_STAG, 710}, {item::INSECT_ID_SAW_STAG, 750}, {item::INSECT_ID_GIANT_STAG, 790},
            {item::INSECT_ID_RAINBOW_STAG, 820}, {item::INSECT_ID_CYCLOMMATUS_STAG, 840},
            {item::INSECT_ID_GOLDEN_STAG, 860}, {item::INSECT_ID_HORNED_DYNASTID, 880},
            {item::INSECT_ID_HORNED_ATLAS, 910}, {item::INSECT_ID_HORNED_ELEPHANT, 930},
            {item::INSECT_ID_HORNED_HERCULES, 950}, {item::INSECT_ID_GOLIATH_BEETLE, 1000},
        },
        // 7, period 3
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 30}, {item::INSECT_ID_YELLOW_BUTTERFLY, 60},
            {item::INSECT_ID_TIGER_BUTTERFLY, 70}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 75},
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 155}, {item::INSECT_ID_AGRIAS_BUTTERFLY, 215},
            {item::INSECT_ID_RAJA_B_BUTTERFLY, 265}, {item::INSECT_ID_BIRDWING_BUTTERFLY, 315},
            {item::INSECT_ID_LONG_LOCUST, 345}, {item::INSECT_ID_MIGRATORY_LOCUST, 365},
            {item::INSECT_ID_ORCHID_MANTIS, 385}, {item::INSECT_ID_LANTERN_FLY, 415},
            {item::INSECT_ID_BANDED_DRAGONFLY, 465}, {item::INSECT_ID_PETALTAIL_DRAGONFLY, 505},
            {item::INSECT_ID_WALKING_STICK, 535}, {item::INSECT_ID_VIOLIN_BEETLE, 545},
            {item::INSECT_ID_LONGHORN_BEETLE, 555}, {item::INSECT_ID_FRUIT_BEETLE, 590},
            {item::INSECT_ID_SCARAB_BEETLE, 650}, {item::INSECT_ID_JEWEL_BEETLE, 680},
            {item::INSECT_ID_MIYAMA_STAG, 710}, {item::INSECT_ID_SAW_STAG, 750}, {item::INSECT_ID_GIANT_STAG, 790},
            {item::INSECT_ID_RAINBOW_STAG, 820}, {item::INSECT_ID_CYCLOMMATUS_STAG, 840},
            {item::INSECT_ID_GOLDEN_STAG, 860}, {item::INSECT_ID_HORNED_DYNASTID, 880},
            {item::INSECT_ID_HORNED_ATLAS, 910}, {item::INSECT_ID_HORNED_ELEPHANT, 930},
            {item::INSECT_ID_HORNED_HERCULES, 950}, {item::INSECT_ID_GOLIATH_BEETLE, 1000},
        },
        // 7, period 4
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 30}, {item::INSECT_ID_YELLOW_BUTTERFLY, 60},
            {item::INSECT_ID_TIGER_BUTTERFLY, 70}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 75},
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 155}, {item::INSECT_ID_AGRIAS_BUTTERFLY, 215},
            {item::INSECT_ID_RAJA_B_BUTTERFLY, 265}, {item::INSECT_ID_BIRDWING_BUTTERFLY, 315},
            {item::INSECT_ID_LONG_LOCUST, 345}, {item::INSECT_ID_MIGRATORY_LOCUST, 365},
            {item::INSECT_ID_ORCHID_MANTIS, 385}, {item::INSECT_ID_LANTERN_FLY, 415},
            {item::INSECT_ID_BANDED_DRAGONFLY, 465}, {item::INSECT_ID_PETALTAIL_DRAGONFLY, 505},
            {item::INSECT_ID_WALKING_STICK, 535}, {item::INSECT_ID_VIOLIN_BEETLE, 545},
            {item::INSECT_ID_LONGHORN_BEETLE, 555}, {item::INSECT_ID_FRUIT_BEETLE, 590},
            {item::INSECT_ID_SCARAB_BEETLE, 650}, {item::INSECT_ID_JEWEL_BEETLE, 680},
            {item::INSECT_ID_MIYAMA_STAG, 710}, {item::INSECT_ID_SAW_STAG, 750}, {item::INSECT_ID_GIANT_STAG, 790},
            {item::INSECT_ID_RAINBOW_STAG, 820}, {item::INSECT_ID_CYCLOMMATUS_STAG, 840},
            {item::INSECT_ID_GOLDEN_STAG, 860}, {item::INSECT_ID_HORNED_DYNASTID, 880},
            {item::INSECT_ID_HORNED_ATLAS, 910}, {item::INSECT_ID_HORNED_ELEPHANT, 930},
            {item::INSECT_ID_HORNED_HERCULES, 950}, {item::INSECT_ID_GOLIATH_BEETLE, 1000},
        },
        // 7, period 5
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 30}, {item::INSECT_ID_YELLOW_BUTTERFLY, 60},
            {item::INSECT_ID_TIGER_BUTTERFLY, 70}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 75},
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 155}, {item::INSECT_ID_AGRIAS_BUTTERFLY, 215},
            {item::INSECT_ID_RAJA_B_BUTTERFLY, 265}, {item::INSECT_ID_BIRDWING_BUTTERFLY, 315},
            {item::INSECT_ID_LONG_LOCUST, 345}, {item::INSECT_ID_MIGRATORY_LOCUST, 365},
            {item::INSECT_ID_ORCHID_MANTIS, 385}, {item::INSECT_ID_LANTERN_FLY, 415},
            {item::INSECT_ID_BANDED_DRAGONFLY, 465}, {item::INSECT_ID_PETALTAIL_DRAGONFLY, 505},
            {item::INSECT_ID_WALKING_STICK, 535}, {item::INSECT_ID_VIOLIN_BEETLE, 545},
            {item::INSECT_ID_LONGHORN_BEETLE, 555}, {item::INSECT_ID_FRUIT_BEETLE, 590},
            {item::INSECT_ID_SCARAB_BEETLE, 650}, {item::INSECT_ID_JEWEL_BEETLE, 680},
            {item::INSECT_ID_MIYAMA_STAG, 710}, {item::INSECT_ID_SAW_STAG, 750}, {item::INSECT_ID_GIANT_STAG, 790},
            {item::INSECT_ID_RAINBOW_STAG, 820}, {item::INSECT_ID_CYCLOMMATUS_STAG, 840},
            {item::INSECT_ID_GOLDEN_STAG, 860}, {item::INSECT_ID_HORNED_DYNASTID, 880},
            {item::INSECT_ID_HORNED_ATLAS, 910}, {item::INSECT_ID_HORNED_ELEPHANT, 930},
            {item::INSECT_ID_HORNED_HERCULES, 950}, {item::INSECT_ID_GOLIATH_BEETLE, 1000},
        },
    },
    {
        // 8, period 0
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 30}, {item::INSECT_ID_YELLOW_BUTTERFLY, 60},
            {item::INSECT_ID_MOLE_CRICKET, 210}, {item::INSECT_ID_WALKING_STICK, 450}, {item::INSECT_ID_PILL_BUG, 775},
            {item::INSECT_ID_CENTIPEDE, 1000},
        },
        // 8, period 1
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 30}, {item::INSECT_ID_YELLOW_BUTTERFLY, 60},
            {item::INSECT_ID_MOLE_CRICKET, 210}, {item::INSECT_ID_WALKING_STICK, 450}, {item::INSECT_ID_PILL_BUG, 775},
            {item::INSECT_ID_CENTIPEDE, 1000},
        },
        // 8, period 2
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 30}, {item::INSECT_ID_YELLOW_BUTTERFLY, 60},
            {item::INSECT_ID_MOLE_CRICKET, 210}, {item::INSECT_ID_WALKING_STICK, 450}, {item::INSECT_ID_PILL_BUG, 775},
            {item::INSECT_ID_CENTIPEDE, 1000},
        },
        // 8, period 3
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 30}, {item::INSECT_ID_YELLOW_BUTTERFLY, 60},
            {item::INSECT_ID_MOLE_CRICKET, 210}, {item::INSECT_ID_WALKING_STICK, 450}, {item::INSECT_ID_PILL_BUG, 775},
            {item::INSECT_ID_CENTIPEDE, 1000},
        },
        // 8, period 4
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 30}, {item::INSECT_ID_YELLOW_BUTTERFLY, 60},
            {item::INSECT_ID_MOLE_CRICKET, 210}, {item::INSECT_ID_WALKING_STICK, 450}, {item::INSECT_ID_PILL_BUG, 775},
            {item::INSECT_ID_CENTIPEDE, 1000},
        },
        // 8, period 5
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 30}, {item::INSECT_ID_YELLOW_BUTTERFLY, 60},
            {item::INSECT_ID_MOLE_CRICKET, 210}, {item::INSECT_ID_WALKING_STICK, 450}, {item::INSECT_ID_PILL_BUG, 775},
            {item::INSECT_ID_CENTIPEDE, 1000},
        },
    },
    {
        // 9, period 0
        {
            {item::INSECT_ID_PEACOCK_BUTTERFLY, 5}, {item::INSECT_ID_MIGRATORY_LOCUST, 15},
            {item::INSECT_ID_MANTIS, 25}, {item::INSECT_ID_WALKING_STICK, 35}, {item::INSECT_ID_FIREFLY, 835},
            {item::INSECT_ID_SAW_STAG, 865}, {item::INSECT_ID_GIANT_STAG, 875}, {item::INSECT_ID_RAINBOW_STAG, 880},
            {item::INSECT_ID_HORNED_DYNASTID, 960}, {item::INSECT_ID_HORNED_ATLAS, 970},
            {item::INSECT_ID_HORNED_ELEPHANT, 975}, {item::INSECT_ID_HORNED_HERCULES, 980},
            {item::INSECT_ID_GOLIATH_BEETLE, 1000},
        },
        // 9, period 1
        {
            {item::INSECT_ID_PEACOCK_BUTTERFLY, 5}, {item::INSECT_ID_MIGRATORY_LOCUST, 15},
            {item::INSECT_ID_MANTIS, 25}, {item::INSECT_ID_WALKING_STICK, 35}, {item::INSECT_ID_FIREFLY, 835},
            {item::INSECT_ID_SAW_STAG, 865}, {item::INSECT_ID_GIANT_STAG, 875}, {item::INSECT_ID_RAINBOW_STAG, 880},
            {item::INSECT_ID_HORNED_DYNASTID, 960}, {item::INSECT_ID_HORNED_ATLAS, 970},
            {item::INSECT_ID_HORNED_ELEPHANT, 975}, {item::INSECT_ID_HORNED_HERCULES, 980},
            {item::INSECT_ID_GOLIATH_BEETLE, 1000},
        },
        // 9, period 2
        {
            {item::INSECT_ID_PEACOCK_BUTTERFLY, 5}, {item::INSECT_ID_MIGRATORY_LOCUST, 15},
            {item::INSECT_ID_MANTIS, 25}, {item::INSECT_ID_WALKING_STICK, 35}, {item::INSECT_ID_FIREFLY, 835},
            {item::INSECT_ID_SAW_STAG, 865}, {item::INSECT_ID_GIANT_STAG, 875}, {item::INSECT_ID_RAINBOW_STAG, 880},
            {item::INSECT_ID_HORNED_DYNASTID, 960}, {item::INSECT_ID_HORNED_ATLAS, 970},
            {item::INSECT_ID_HORNED_ELEPHANT, 975}, {item::INSECT_ID_HORNED_HERCULES, 980},
            {item::INSECT_ID_GOLIATH_BEETLE, 1000},
        },
        // 9, period 3
        {
            {item::INSECT_ID_PEACOCK_BUTTERFLY, 5}, {item::INSECT_ID_MIGRATORY_LOCUST, 15},
            {item::INSECT_ID_MANTIS, 25}, {item::INSECT_ID_WALKING_STICK, 35}, {item::INSECT_ID_FIREFLY, 835},
            {item::INSECT_ID_SAW_STAG, 865}, {item::INSECT_ID_GIANT_STAG, 875}, {item::INSECT_ID_RAINBOW_STAG, 880},
            {item::INSECT_ID_HORNED_DYNASTID, 960}, {item::INSECT_ID_HORNED_ATLAS, 970},
            {item::INSECT_ID_HORNED_ELEPHANT, 975}, {item::INSECT_ID_HORNED_HERCULES, 980},
            {item::INSECT_ID_GOLIATH_BEETLE, 1000},
        },
        // 9, period 4
        {
            {item::INSECT_ID_PEACOCK_BUTTERFLY, 5}, {item::INSECT_ID_MIGRATORY_LOCUST, 15},
            {item::INSECT_ID_MANTIS, 25}, {item::INSECT_ID_WALKING_STICK, 35}, {item::INSECT_ID_FIREFLY, 835},
            {item::INSECT_ID_SAW_STAG, 865}, {item::INSECT_ID_GIANT_STAG, 875}, {item::INSECT_ID_RAINBOW_STAG, 880},
            {item::INSECT_ID_HORNED_DYNASTID, 960}, {item::INSECT_ID_HORNED_ATLAS, 970},
            {item::INSECT_ID_HORNED_ELEPHANT, 975}, {item::INSECT_ID_HORNED_HERCULES, 980},
            {item::INSECT_ID_GOLIATH_BEETLE, 1000},
        },
        // 9, period 5
        {
            {item::INSECT_ID_PEACOCK_BUTTERFLY, 5}, {item::INSECT_ID_MIGRATORY_LOCUST, 15},
            {item::INSECT_ID_MANTIS, 25}, {item::INSECT_ID_WALKING_STICK, 35}, {item::INSECT_ID_FIREFLY, 835},
            {item::INSECT_ID_SAW_STAG, 865}, {item::INSECT_ID_GIANT_STAG, 875}, {item::INSECT_ID_RAINBOW_STAG, 880},
            {item::INSECT_ID_HORNED_DYNASTID, 960}, {item::INSECT_ID_HORNED_ATLAS, 970},
            {item::INSECT_ID_HORNED_ELEPHANT, 975}, {item::INSECT_ID_HORNED_HERCULES, 980},
            {item::INSECT_ID_GOLIATH_BEETLE, 1000},
        },
    },
    {
        // 10, period 0
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 5}, {item::INSECT_ID_YELLOW_BUTTERFLY, 10},
            {item::INSECT_ID_LONG_LOCUST, 15}, {item::INSECT_ID_MANTIS, 20}, {item::INSECT_ID_RED_DRAGONFLY, 40},
            {item::INSECT_ID_DARNER_DRAGONFLY, 60}, {item::INSECT_ID_BANDED_DRAGONFLY, 610},
            {item::INSECT_ID_PETALTAIL_DRAGONFLY, 970}, {item::INSECT_ID_FRUIT_BEETLE, 975},
            {item::INSECT_ID_JEWEL_BEETLE, 980}, {item::INSECT_ID_MIYAMA_STAG, 985}, {item::INSECT_ID_SAW_STAG, 990},
            {item::INSECT_ID_HORNED_DYNASTID, 995}, {item::INSECT_ID_HORNED_ATLAS, 1000},
        },
        // 10, period 1
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 5}, {item::INSECT_ID_YELLOW_BUTTERFLY, 10},
            {item::INSECT_ID_LONG_LOCUST, 15}, {item::INSECT_ID_MANTIS, 20}, {item::INSECT_ID_RED_DRAGONFLY, 40},
            {item::INSECT_ID_DARNER_DRAGONFLY, 60}, {item::INSECT_ID_BANDED_DRAGONFLY, 610},
            {item::INSECT_ID_PETALTAIL_DRAGONFLY, 970}, {item::INSECT_ID_FRUIT_BEETLE, 975},
            {item::INSECT_ID_JEWEL_BEETLE, 980}, {item::INSECT_ID_MIYAMA_STAG, 985}, {item::INSECT_ID_SAW_STAG, 990},
            {item::INSECT_ID_HORNED_DYNASTID, 995}, {item::INSECT_ID_HORNED_ATLAS, 1000},
        },
        // 10, period 2
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 5}, {item::INSECT_ID_YELLOW_BUTTERFLY, 10},
            {item::INSECT_ID_LONG_LOCUST, 15}, {item::INSECT_ID_MANTIS, 20}, {item::INSECT_ID_RED_DRAGONFLY, 40},
            {item::INSECT_ID_DARNER_DRAGONFLY, 60}, {item::INSECT_ID_BANDED_DRAGONFLY, 610},
            {item::INSECT_ID_PETALTAIL_DRAGONFLY, 970}, {item::INSECT_ID_FRUIT_BEETLE, 975},
            {item::INSECT_ID_JEWEL_BEETLE, 980}, {item::INSECT_ID_MIYAMA_STAG, 985}, {item::INSECT_ID_SAW_STAG, 990},
            {item::INSECT_ID_HORNED_DYNASTID, 995}, {item::INSECT_ID_HORNED_ATLAS, 1000},
        },
        // 10, period 3
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 5}, {item::INSECT_ID_YELLOW_BUTTERFLY, 10},
            {item::INSECT_ID_LONG_LOCUST, 15}, {item::INSECT_ID_MANTIS, 20}, {item::INSECT_ID_RED_DRAGONFLY, 40},
            {item::INSECT_ID_DARNER_DRAGONFLY, 60}, {item::INSECT_ID_BANDED_DRAGONFLY, 610},
            {item::INSECT_ID_PETALTAIL_DRAGONFLY, 970}, {item::INSECT_ID_FRUIT_BEETLE, 975},
            {item::INSECT_ID_JEWEL_BEETLE, 980}, {item::INSECT_ID_MIYAMA_STAG, 985}, {item::INSECT_ID_SAW_STAG, 990},
            {item::INSECT_ID_HORNED_DYNASTID, 995}, {item::INSECT_ID_HORNED_ATLAS, 1000},
        },
        // 10, period 4
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 5}, {item::INSECT_ID_YELLOW_BUTTERFLY, 10},
            {item::INSECT_ID_LONG_LOCUST, 15}, {item::INSECT_ID_MANTIS, 20}, {item::INSECT_ID_RED_DRAGONFLY, 40},
            {item::INSECT_ID_DARNER_DRAGONFLY, 60}, {item::INSECT_ID_BANDED_DRAGONFLY, 610},
            {item::INSECT_ID_PETALTAIL_DRAGONFLY, 970}, {item::INSECT_ID_FRUIT_BEETLE, 975},
            {item::INSECT_ID_JEWEL_BEETLE, 980}, {item::INSECT_ID_MIYAMA_STAG, 985}, {item::INSECT_ID_SAW_STAG, 990},
            {item::INSECT_ID_HORNED_DYNASTID, 995}, {item::INSECT_ID_HORNED_ATLAS, 1000},
        },
        // 10, period 5
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 5}, {item::INSECT_ID_YELLOW_BUTTERFLY, 10},
            {item::INSECT_ID_LONG_LOCUST, 15}, {item::INSECT_ID_MANTIS, 20}, {item::INSECT_ID_RED_DRAGONFLY, 40},
            {item::INSECT_ID_DARNER_DRAGONFLY, 60}, {item::INSECT_ID_BANDED_DRAGONFLY, 610},
            {item::INSECT_ID_PETALTAIL_DRAGONFLY, 970}, {item::INSECT_ID_FRUIT_BEETLE, 975},
            {item::INSECT_ID_JEWEL_BEETLE, 980}, {item::INSECT_ID_MIYAMA_STAG, 985}, {item::INSECT_ID_SAW_STAG, 990},
            {item::INSECT_ID_HORNED_DYNASTID, 995}, {item::INSECT_ID_HORNED_ATLAS, 1000},
        },
    },
    {
        // 11, period 0
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 130}, {item::INSECT_ID_YELLOW_BUTTERFLY, 250},
            {item::INSECT_ID_TIGER_BUTTERFLY, 310}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 320},
            {item::INSECT_ID_AGRIAS_BUTTERFLY, 330}, {item::INSECT_ID_RAJA_B_BUTTERFLY, 340},
            {item::INSECT_ID_BIRDWING_BUTTERFLY, 345}, {item::INSECT_ID_LONG_LOCUST, 395},
            {item::INSECT_ID_MIGRATORY_LOCUST, 415}, {item::INSECT_ID_MANTIS, 435},
            {item::INSECT_ID_ORCHID_MANTIS, 445}, {item::INSECT_ID_BROWN_CICADA, 545},
            {item::INSECT_ID_ROBUST_CICADA, 645}, {item::INSECT_ID_WALKER_CICADA, 715},
            {item::INSECT_ID_DARNER_DRAGONFLY, 815}, {item::INSECT_ID_BANDED_DRAGONFLY, 835},
            {item::INSECT_ID_DIVING_BEETLE, 845}, {item::INSECT_ID_GRASSHOPPER, 865},
            {item::INSECT_ID_LONGHORN_BEETLE, 885}, {item::INSECT_ID_FRUIT_BEETLE, 920},
            {item::INSECT_ID_JEWEL_BEETLE, 945}, {item::INSECT_ID_MIYAMA_STAG, 955}, {item::INSECT_ID_SAW_STAG, 965},
            {item::INSECT_ID_GIANT_STAG, 970}, {item::INSECT_ID_RAINBOW_STAG, 975},
            {item::INSECT_ID_HORNED_DYNASTID, 995}, {item::INSECT_ID_HORNED_ATLAS, 1000},
        },
        // 11, period 1
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 130}, {item::INSECT_ID_YELLOW_BUTTERFLY, 250},
            {item::INSECT_ID_TIGER_BUTTERFLY, 310}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 320},
            {item::INSECT_ID_AGRIAS_BUTTERFLY, 330}, {item::INSECT_ID_RAJA_B_BUTTERFLY, 340},
            {item::INSECT_ID_BIRDWING_BUTTERFLY, 345}, {item::INSECT_ID_LONG_LOCUST, 395},
            {item::INSECT_ID_MIGRATORY_LOCUST, 415}, {item::INSECT_ID_MANTIS, 435},
            {item::INSECT_ID_ORCHID_MANTIS, 445}, {item::INSECT_ID_BROWN_CICADA, 545},
            {item::INSECT_ID_ROBUST_CICADA, 645}, {item::INSECT_ID_WALKER_CICADA, 715},
            {item::INSECT_ID_DARNER_DRAGONFLY, 815}, {item::INSECT_ID_BANDED_DRAGONFLY, 835},
            {item::INSECT_ID_DIVING_BEETLE, 845}, {item::INSECT_ID_GRASSHOPPER, 865},
            {item::INSECT_ID_LONGHORN_BEETLE, 885}, {item::INSECT_ID_FRUIT_BEETLE, 920},
            {item::INSECT_ID_JEWEL_BEETLE, 945}, {item::INSECT_ID_MIYAMA_STAG, 955}, {item::INSECT_ID_SAW_STAG, 965},
            {item::INSECT_ID_GIANT_STAG, 970}, {item::INSECT_ID_RAINBOW_STAG, 975},
            {item::INSECT_ID_HORNED_DYNASTID, 995}, {item::INSECT_ID_HORNED_ATLAS, 1000},
        },
        // 11, period 2
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 130}, {item::INSECT_ID_YELLOW_BUTTERFLY, 250},
            {item::INSECT_ID_TIGER_BUTTERFLY, 310}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 320},
            {item::INSECT_ID_AGRIAS_BUTTERFLY, 330}, {item::INSECT_ID_RAJA_B_BUTTERFLY, 340},
            {item::INSECT_ID_BIRDWING_BUTTERFLY, 345}, {item::INSECT_ID_LONG_LOCUST, 395},
            {item::INSECT_ID_MIGRATORY_LOCUST, 415}, {item::INSECT_ID_MANTIS, 435},
            {item::INSECT_ID_ORCHID_MANTIS, 445}, {item::INSECT_ID_BROWN_CICADA, 545},
            {item::INSECT_ID_ROBUST_CICADA, 645}, {item::INSECT_ID_WALKER_CICADA, 715},
            {item::INSECT_ID_DARNER_DRAGONFLY, 815}, {item::INSECT_ID_BANDED_DRAGONFLY, 835},
            {item::INSECT_ID_DIVING_BEETLE, 845}, {item::INSECT_ID_GRASSHOPPER, 865},
            {item::INSECT_ID_LONGHORN_BEETLE, 885}, {item::INSECT_ID_FRUIT_BEETLE, 920},
            {item::INSECT_ID_JEWEL_BEETLE, 945}, {item::INSECT_ID_MIYAMA_STAG, 955}, {item::INSECT_ID_SAW_STAG, 965},
            {item::INSECT_ID_GIANT_STAG, 970}, {item::INSECT_ID_RAINBOW_STAG, 975},
            {item::INSECT_ID_HORNED_DYNASTID, 995}, {item::INSECT_ID_HORNED_ATLAS, 1000},
        },
        // 11, period 3
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 130}, {item::INSECT_ID_YELLOW_BUTTERFLY, 250},
            {item::INSECT_ID_TIGER_BUTTERFLY, 310}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 320},
            {item::INSECT_ID_AGRIAS_BUTTERFLY, 330}, {item::INSECT_ID_RAJA_B_BUTTERFLY, 340},
            {item::INSECT_ID_BIRDWING_BUTTERFLY, 345}, {item::INSECT_ID_LONG_LOCUST, 395},
            {item::INSECT_ID_MIGRATORY_LOCUST, 415}, {item::INSECT_ID_MANTIS, 435},
            {item::INSECT_ID_ORCHID_MANTIS, 445}, {item::INSECT_ID_BROWN_CICADA, 545},
            {item::INSECT_ID_ROBUST_CICADA, 645}, {item::INSECT_ID_WALKER_CICADA, 715},
            {item::INSECT_ID_DARNER_DRAGONFLY, 815}, {item::INSECT_ID_BANDED_DRAGONFLY, 835},
            {item::INSECT_ID_DIVING_BEETLE, 845}, {item::INSECT_ID_GRASSHOPPER, 865},
            {item::INSECT_ID_LONGHORN_BEETLE, 885}, {item::INSECT_ID_FRUIT_BEETLE, 920},
            {item::INSECT_ID_JEWEL_BEETLE, 945}, {item::INSECT_ID_MIYAMA_STAG, 955}, {item::INSECT_ID_SAW_STAG, 965},
            {item::INSECT_ID_GIANT_STAG, 970}, {item::INSECT_ID_RAINBOW_STAG, 975},
            {item::INSECT_ID_HORNED_DYNASTID, 995}, {item::INSECT_ID_HORNED_ATLAS, 1000},
        },
        // 11, period 4
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 130}, {item::INSECT_ID_YELLOW_BUTTERFLY, 250},
            {item::INSECT_ID_TIGER_BUTTERFLY, 310}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 320},
            {item::INSECT_ID_AGRIAS_BUTTERFLY, 330}, {item::INSECT_ID_RAJA_B_BUTTERFLY, 340},
            {item::INSECT_ID_BIRDWING_BUTTERFLY, 345}, {item::INSECT_ID_LONG_LOCUST, 395},
            {item::INSECT_ID_MIGRATORY_LOCUST, 415}, {item::INSECT_ID_MANTIS, 435},
            {item::INSECT_ID_ORCHID_MANTIS, 445}, {item::INSECT_ID_BROWN_CICADA, 545},
            {item::INSECT_ID_ROBUST_CICADA, 645}, {item::INSECT_ID_WALKER_CICADA, 715},
            {item::INSECT_ID_DARNER_DRAGONFLY, 815}, {item::INSECT_ID_BANDED_DRAGONFLY, 835},
            {item::INSECT_ID_DIVING_BEETLE, 845}, {item::INSECT_ID_GRASSHOPPER, 865},
            {item::INSECT_ID_LONGHORN_BEETLE, 885}, {item::INSECT_ID_FRUIT_BEETLE, 920},
            {item::INSECT_ID_JEWEL_BEETLE, 945}, {item::INSECT_ID_MIYAMA_STAG, 955}, {item::INSECT_ID_SAW_STAG, 965},
            {item::INSECT_ID_GIANT_STAG, 970}, {item::INSECT_ID_RAINBOW_STAG, 975},
            {item::INSECT_ID_HORNED_DYNASTID, 995}, {item::INSECT_ID_HORNED_ATLAS, 1000},
        },
        // 11, period 5
        {
            {item::INSECT_ID_COMMON_BUTTERFLY, 130}, {item::INSECT_ID_YELLOW_BUTTERFLY, 250},
            {item::INSECT_ID_TIGER_BUTTERFLY, 310}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 320},
            {item::INSECT_ID_AGRIAS_BUTTERFLY, 330}, {item::INSECT_ID_RAJA_B_BUTTERFLY, 340},
            {item::INSECT_ID_BIRDWING_BUTTERFLY, 345}, {item::INSECT_ID_LONG_LOCUST, 395},
            {item::INSECT_ID_MIGRATORY_LOCUST, 415}, {item::INSECT_ID_MANTIS, 435},
            {item::INSECT_ID_ORCHID_MANTIS, 445}, {item::INSECT_ID_BROWN_CICADA, 545},
            {item::INSECT_ID_ROBUST_CICADA, 645}, {item::INSECT_ID_WALKER_CICADA, 715},
            {item::INSECT_ID_DARNER_DRAGONFLY, 815}, {item::INSECT_ID_BANDED_DRAGONFLY, 835},
            {item::INSECT_ID_DIVING_BEETLE, 845}, {item::INSECT_ID_GRASSHOPPER, 865},
            {item::INSECT_ID_LONGHORN_BEETLE, 885}, {item::INSECT_ID_FRUIT_BEETLE, 920},
            {item::INSECT_ID_JEWEL_BEETLE, 945}, {item::INSECT_ID_MIYAMA_STAG, 955}, {item::INSECT_ID_SAW_STAG, 965},
            {item::INSECT_ID_GIANT_STAG, 970}, {item::INSECT_ID_RAINBOW_STAG, 975},
            {item::INSECT_ID_HORNED_DYNASTID, 995}, {item::INSECT_ID_HORNED_ATLAS, 1000},
        },
    },
    {
        // 12, period 0
        {
            {item::INSECT_ID_TIGER_BUTTERFLY, 60}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 80},
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 180}, {item::INSECT_ID_AGRIAS_BUTTERFLY, 230},
            {item::INSECT_ID_RAJA_B_BUTTERFLY, 280}, {item::INSECT_ID_BIRDWING_BUTTERFLY, 310},
            {item::INSECT_ID_LONG_LOCUST, 360}, {item::INSECT_ID_MIGRATORY_LOCUST, 420}, {item::INSECT_ID_MANTIS, 440},
            {item::INSECT_ID_ORCHID_MANTIS, 490}, {item::INSECT_ID_DARNER_DRAGONFLY, 590},
            {item::INSECT_ID_BANDED_DRAGONFLY, 610}, {item::INSECT_ID_PETALTAIL_DRAGONFLY, 660},
            {item::INSECT_ID_DIVING_BEETLE, 670}, {item::INSECT_ID_GRASSHOPPER, 690},
            {item::INSECT_ID_LONGHORN_BEETLE, 710}, {item::INSECT_ID_FRUIT_BEETLE, 740},
            {item::INSECT_ID_SCARAB_BEETLE, 780}, {item::INSECT_ID_JEWEL_BEETLE, 830},
            {item::INSECT_ID_MIYAMA_STAG, 880}, {item::INSECT_ID_SAW_STAG, 930}, {item::INSECT_ID_GIANT_STAG, 940},
            {item::INSECT_ID_RAINBOW_STAG, 950}, {item::INSECT_ID_HORNED_DYNASTID, 1000},
        },
        // 12, period 1
        {
            {item::INSECT_ID_TIGER_BUTTERFLY, 60}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 80},
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 180}, {item::INSECT_ID_AGRIAS_BUTTERFLY, 230},
            {item::INSECT_ID_RAJA_B_BUTTERFLY, 280}, {item::INSECT_ID_BIRDWING_BUTTERFLY, 310},
            {item::INSECT_ID_LONG_LOCUST, 360}, {item::INSECT_ID_MIGRATORY_LOCUST, 420}, {item::INSECT_ID_MANTIS, 440},
            {item::INSECT_ID_ORCHID_MANTIS, 490}, {item::INSECT_ID_DARNER_DRAGONFLY, 590},
            {item::INSECT_ID_BANDED_DRAGONFLY, 610}, {item::INSECT_ID_PETALTAIL_DRAGONFLY, 660},
            {item::INSECT_ID_DIVING_BEETLE, 670}, {item::INSECT_ID_GRASSHOPPER, 690},
            {item::INSECT_ID_LONGHORN_BEETLE, 710}, {item::INSECT_ID_FRUIT_BEETLE, 740},
            {item::INSECT_ID_SCARAB_BEETLE, 780}, {item::INSECT_ID_JEWEL_BEETLE, 830},
            {item::INSECT_ID_MIYAMA_STAG, 880}, {item::INSECT_ID_SAW_STAG, 930}, {item::INSECT_ID_GIANT_STAG, 940},
            {item::INSECT_ID_RAINBOW_STAG, 950}, {item::INSECT_ID_HORNED_DYNASTID, 1000},
        },
        // 12, period 2
        {
            {item::INSECT_ID_TIGER_BUTTERFLY, 60}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 80},
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 180}, {item::INSECT_ID_AGRIAS_BUTTERFLY, 230},
            {item::INSECT_ID_RAJA_B_BUTTERFLY, 280}, {item::INSECT_ID_BIRDWING_BUTTERFLY, 310},
            {item::INSECT_ID_LONG_LOCUST, 360}, {item::INSECT_ID_MIGRATORY_LOCUST, 420}, {item::INSECT_ID_MANTIS, 440},
            {item::INSECT_ID_ORCHID_MANTIS, 490}, {item::INSECT_ID_DARNER_DRAGONFLY, 590},
            {item::INSECT_ID_BANDED_DRAGONFLY, 610}, {item::INSECT_ID_PETALTAIL_DRAGONFLY, 660},
            {item::INSECT_ID_DIVING_BEETLE, 670}, {item::INSECT_ID_GRASSHOPPER, 690},
            {item::INSECT_ID_LONGHORN_BEETLE, 710}, {item::INSECT_ID_FRUIT_BEETLE, 740},
            {item::INSECT_ID_SCARAB_BEETLE, 780}, {item::INSECT_ID_JEWEL_BEETLE, 830},
            {item::INSECT_ID_MIYAMA_STAG, 880}, {item::INSECT_ID_SAW_STAG, 930}, {item::INSECT_ID_GIANT_STAG, 940},
            {item::INSECT_ID_RAINBOW_STAG, 950}, {item::INSECT_ID_HORNED_DYNASTID, 1000},
        },
        // 12, period 3
        {
            {item::INSECT_ID_TIGER_BUTTERFLY, 60}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 80},
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 180}, {item::INSECT_ID_AGRIAS_BUTTERFLY, 230},
            {item::INSECT_ID_RAJA_B_BUTTERFLY, 280}, {item::INSECT_ID_BIRDWING_BUTTERFLY, 310},
            {item::INSECT_ID_LONG_LOCUST, 360}, {item::INSECT_ID_MIGRATORY_LOCUST, 420}, {item::INSECT_ID_MANTIS, 440},
            {item::INSECT_ID_ORCHID_MANTIS, 490}, {item::INSECT_ID_DARNER_DRAGONFLY, 590},
            {item::INSECT_ID_BANDED_DRAGONFLY, 610}, {item::INSECT_ID_PETALTAIL_DRAGONFLY, 660},
            {item::INSECT_ID_DIVING_BEETLE, 670}, {item::INSECT_ID_GRASSHOPPER, 690},
            {item::INSECT_ID_LONGHORN_BEETLE, 710}, {item::INSECT_ID_FRUIT_BEETLE, 740},
            {item::INSECT_ID_SCARAB_BEETLE, 780}, {item::INSECT_ID_JEWEL_BEETLE, 830},
            {item::INSECT_ID_MIYAMA_STAG, 880}, {item::INSECT_ID_SAW_STAG, 930}, {item::INSECT_ID_GIANT_STAG, 940},
            {item::INSECT_ID_RAINBOW_STAG, 950}, {item::INSECT_ID_HORNED_DYNASTID, 1000},
        },
        // 12, period 4
        {
            {item::INSECT_ID_TIGER_BUTTERFLY, 60}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 80},
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 180}, {item::INSECT_ID_AGRIAS_BUTTERFLY, 230},
            {item::INSECT_ID_RAJA_B_BUTTERFLY, 280}, {item::INSECT_ID_BIRDWING_BUTTERFLY, 310},
            {item::INSECT_ID_LONG_LOCUST, 360}, {item::INSECT_ID_MIGRATORY_LOCUST, 420}, {item::INSECT_ID_MANTIS, 440},
            {item::INSECT_ID_ORCHID_MANTIS, 490}, {item::INSECT_ID_DARNER_DRAGONFLY, 590},
            {item::INSECT_ID_BANDED_DRAGONFLY, 610}, {item::INSECT_ID_PETALTAIL_DRAGONFLY, 660},
            {item::INSECT_ID_DIVING_BEETLE, 670}, {item::INSECT_ID_GRASSHOPPER, 690},
            {item::INSECT_ID_LONGHORN_BEETLE, 710}, {item::INSECT_ID_FRUIT_BEETLE, 740},
            {item::INSECT_ID_SCARAB_BEETLE, 780}, {item::INSECT_ID_JEWEL_BEETLE, 830},
            {item::INSECT_ID_MIYAMA_STAG, 880}, {item::INSECT_ID_SAW_STAG, 930}, {item::INSECT_ID_GIANT_STAG, 940},
            {item::INSECT_ID_RAINBOW_STAG, 950}, {item::INSECT_ID_HORNED_DYNASTID, 1000},
        },
        // 12, period 5
        {
            {item::INSECT_ID_TIGER_BUTTERFLY, 60}, {item::INSECT_ID_PEACOCK_BUTTERFLY, 80},
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 180}, {item::INSECT_ID_AGRIAS_BUTTERFLY, 230},
            {item::INSECT_ID_RAJA_B_BUTTERFLY, 280}, {item::INSECT_ID_BIRDWING_BUTTERFLY, 310},
            {item::INSECT_ID_LONG_LOCUST, 360}, {item::INSECT_ID_MIGRATORY_LOCUST, 420}, {item::INSECT_ID_MANTIS, 440},
            {item::INSECT_ID_ORCHID_MANTIS, 490}, {item::INSECT_ID_DARNER_DRAGONFLY, 590},
            {item::INSECT_ID_BANDED_DRAGONFLY, 610}, {item::INSECT_ID_PETALTAIL_DRAGONFLY, 660},
            {item::INSECT_ID_DIVING_BEETLE, 670}, {item::INSECT_ID_GRASSHOPPER, 690},
            {item::INSECT_ID_LONGHORN_BEETLE, 710}, {item::INSECT_ID_FRUIT_BEETLE, 740},
            {item::INSECT_ID_SCARAB_BEETLE, 780}, {item::INSECT_ID_JEWEL_BEETLE, 830},
            {item::INSECT_ID_MIYAMA_STAG, 880}, {item::INSECT_ID_SAW_STAG, 930}, {item::INSECT_ID_GIANT_STAG, 940},
            {item::INSECT_ID_RAINBOW_STAG, 950}, {item::INSECT_ID_HORNED_DYNASTID, 1000},
        },
    },
    {
        // 13, period 0
        {
            {item::INSECT_ID_PEACOCK_BUTTERFLY, 100}, {item::INSECT_ID_MONARCH_BUTTERFLY, 200},
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 350}, {item::INSECT_ID_AGRIAS_BUTTERFLY, 380},
            {item::INSECT_ID_RAJA_B_BUTTERFLY, 400}, {item::INSECT_ID_BIRDWING_BUTTERFLY, 415},
            {item::INSECT_ID_LONG_LOCUST, 465}, {item::INSECT_ID_MIGRATORY_LOCUST, 485},
            {item::INSECT_ID_ORCHID_MANTIS, 535}, {item::INSECT_ID_BANDED_DRAGONFLY, 785},
            {item::INSECT_ID_PETALTAIL_DRAGONFLY, 835}, {item::INSECT_ID_DIVING_BEETLE, 845},
            {item::INSECT_ID_LONGHORN_BEETLE, 865}, {item::INSECT_ID_SCARAB_BEETLE, 900},
            {item::INSECT_ID_MIYAMA_STAG, 910}, {item::INSECT_ID_SAW_STAG, 930}, {item::INSECT_ID_GIANT_STAG, 950},
            {item::INSECT_ID_RAINBOW_STAG, 955}, {item::INSECT_ID_CYCLOMMATUS_STAG, 965},
            {item::INSECT_ID_GOLDEN_STAG, 975}, {item::INSECT_ID_HORNED_ATLAS, 980},
            {item::INSECT_ID_HORNED_ELEPHANT, 990}, {item::INSECT_ID_HORNED_HERCULES, 1000},
        },
        // 13, period 1
        {
            {item::INSECT_ID_PEACOCK_BUTTERFLY, 100}, {item::INSECT_ID_MONARCH_BUTTERFLY, 200},
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 350}, {item::INSECT_ID_AGRIAS_BUTTERFLY, 380},
            {item::INSECT_ID_RAJA_B_BUTTERFLY, 400}, {item::INSECT_ID_BIRDWING_BUTTERFLY, 415},
            {item::INSECT_ID_LONG_LOCUST, 465}, {item::INSECT_ID_MIGRATORY_LOCUST, 485},
            {item::INSECT_ID_ORCHID_MANTIS, 535}, {item::INSECT_ID_BANDED_DRAGONFLY, 785},
            {item::INSECT_ID_PETALTAIL_DRAGONFLY, 835}, {item::INSECT_ID_DIVING_BEETLE, 845},
            {item::INSECT_ID_LONGHORN_BEETLE, 865}, {item::INSECT_ID_SCARAB_BEETLE, 900},
            {item::INSECT_ID_MIYAMA_STAG, 910}, {item::INSECT_ID_SAW_STAG, 930}, {item::INSECT_ID_GIANT_STAG, 950},
            {item::INSECT_ID_RAINBOW_STAG, 955}, {item::INSECT_ID_CYCLOMMATUS_STAG, 965},
            {item::INSECT_ID_GOLDEN_STAG, 975}, {item::INSECT_ID_HORNED_ATLAS, 980},
            {item::INSECT_ID_HORNED_ELEPHANT, 990}, {item::INSECT_ID_HORNED_HERCULES, 1000},
        },
        // 13, period 2
        {
            {item::INSECT_ID_PEACOCK_BUTTERFLY, 100}, {item::INSECT_ID_MONARCH_BUTTERFLY, 200},
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 350}, {item::INSECT_ID_AGRIAS_BUTTERFLY, 380},
            {item::INSECT_ID_RAJA_B_BUTTERFLY, 400}, {item::INSECT_ID_BIRDWING_BUTTERFLY, 415},
            {item::INSECT_ID_LONG_LOCUST, 465}, {item::INSECT_ID_MIGRATORY_LOCUST, 485},
            {item::INSECT_ID_ORCHID_MANTIS, 535}, {item::INSECT_ID_BANDED_DRAGONFLY, 785},
            {item::INSECT_ID_PETALTAIL_DRAGONFLY, 835}, {item::INSECT_ID_DIVING_BEETLE, 845},
            {item::INSECT_ID_LONGHORN_BEETLE, 865}, {item::INSECT_ID_SCARAB_BEETLE, 900},
            {item::INSECT_ID_MIYAMA_STAG, 910}, {item::INSECT_ID_SAW_STAG, 930}, {item::INSECT_ID_GIANT_STAG, 950},
            {item::INSECT_ID_RAINBOW_STAG, 955}, {item::INSECT_ID_CYCLOMMATUS_STAG, 965},
            {item::INSECT_ID_GOLDEN_STAG, 975}, {item::INSECT_ID_HORNED_ATLAS, 980},
            {item::INSECT_ID_HORNED_ELEPHANT, 990}, {item::INSECT_ID_HORNED_HERCULES, 1000},
        },
        // 13, period 3
        {
            {item::INSECT_ID_PEACOCK_BUTTERFLY, 100}, {item::INSECT_ID_MONARCH_BUTTERFLY, 200},
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 350}, {item::INSECT_ID_AGRIAS_BUTTERFLY, 380},
            {item::INSECT_ID_RAJA_B_BUTTERFLY, 400}, {item::INSECT_ID_BIRDWING_BUTTERFLY, 415},
            {item::INSECT_ID_LONG_LOCUST, 465}, {item::INSECT_ID_MIGRATORY_LOCUST, 485},
            {item::INSECT_ID_ORCHID_MANTIS, 535}, {item::INSECT_ID_BANDED_DRAGONFLY, 785},
            {item::INSECT_ID_PETALTAIL_DRAGONFLY, 835}, {item::INSECT_ID_DIVING_BEETLE, 845},
            {item::INSECT_ID_LONGHORN_BEETLE, 865}, {item::INSECT_ID_SCARAB_BEETLE, 900},
            {item::INSECT_ID_MIYAMA_STAG, 910}, {item::INSECT_ID_SAW_STAG, 930}, {item::INSECT_ID_GIANT_STAG, 950},
            {item::INSECT_ID_RAINBOW_STAG, 955}, {item::INSECT_ID_CYCLOMMATUS_STAG, 965},
            {item::INSECT_ID_GOLDEN_STAG, 975}, {item::INSECT_ID_HORNED_ATLAS, 980},
            {item::INSECT_ID_HORNED_ELEPHANT, 990}, {item::INSECT_ID_HORNED_HERCULES, 1000},
        },
        // 13, period 4
        {
            {item::INSECT_ID_PEACOCK_BUTTERFLY, 100}, {item::INSECT_ID_MONARCH_BUTTERFLY, 200},
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 350}, {item::INSECT_ID_AGRIAS_BUTTERFLY, 380},
            {item::INSECT_ID_RAJA_B_BUTTERFLY, 400}, {item::INSECT_ID_BIRDWING_BUTTERFLY, 415},
            {item::INSECT_ID_LONG_LOCUST, 465}, {item::INSECT_ID_MIGRATORY_LOCUST, 485},
            {item::INSECT_ID_ORCHID_MANTIS, 535}, {item::INSECT_ID_BANDED_DRAGONFLY, 785},
            {item::INSECT_ID_PETALTAIL_DRAGONFLY, 835}, {item::INSECT_ID_DIVING_BEETLE, 845},
            {item::INSECT_ID_LONGHORN_BEETLE, 865}, {item::INSECT_ID_SCARAB_BEETLE, 900},
            {item::INSECT_ID_MIYAMA_STAG, 910}, {item::INSECT_ID_SAW_STAG, 930}, {item::INSECT_ID_GIANT_STAG, 950},
            {item::INSECT_ID_RAINBOW_STAG, 955}, {item::INSECT_ID_CYCLOMMATUS_STAG, 965},
            {item::INSECT_ID_GOLDEN_STAG, 975}, {item::INSECT_ID_HORNED_ATLAS, 980},
            {item::INSECT_ID_HORNED_ELEPHANT, 990}, {item::INSECT_ID_HORNED_HERCULES, 1000},
        },
        // 13, period 5
        {
            {item::INSECT_ID_PEACOCK_BUTTERFLY, 100}, {item::INSECT_ID_MONARCH_BUTTERFLY, 200},
            {item::INSECT_ID_EMPEROR_BUTTERFLY, 350}, {item::INSECT_ID_AGRIAS_BUTTERFLY, 380},
            {item::INSECT_ID_RAJA_B_BUTTERFLY, 400}, {item::INSECT_ID_BIRDWING_BUTTERFLY, 415},
            {item::INSECT_ID_LONG_LOCUST, 465}, {item::INSECT_ID_MIGRATORY_LOCUST, 485},
            {item::INSECT_ID_ORCHID_MANTIS, 535}, {item::INSECT_ID_BANDED_DRAGONFLY, 785},
            {item::INSECT_ID_PETALTAIL_DRAGONFLY, 835}, {item::INSECT_ID_DIVING_BEETLE, 845},
            {item::INSECT_ID_LONGHORN_BEETLE, 865}, {item::INSECT_ID_SCARAB_BEETLE, 900},
            {item::INSECT_ID_MIYAMA_STAG, 910}, {item::INSECT_ID_SAW_STAG, 930}, {item::INSECT_ID_GIANT_STAG, 950},
            {item::INSECT_ID_RAINBOW_STAG, 955}, {item::INSECT_ID_CYCLOMMATUS_STAG, 965},
            {item::INSECT_ID_GOLDEN_STAG, 975}, {item::INSECT_ID_HORNED_ATLAS, 980},
            {item::INSECT_ID_HORNED_ELEPHANT, 990}, {item::INSECT_ID_HORNED_HERCULES, 1000},
        },
    },
};

// 0x008720D4
extern const bool g_TourInsectGroups[13][item::INSECT_ID_NUM] = {
    // group 1
    {
        1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
    // group 2
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
    // group 3
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1,
        1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
    // group 4
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
    // group 5
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
    // group 6
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
    // group 7
    {
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1,
        1, 0, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
    // group 8
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
    // group 9
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
    // group 10
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
        1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
    // group 11
    {
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1,
        1, 0, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
    // group 12
    {
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1,
        1, 0, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
    // group 13
    {
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1,
        1, 0, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
};

// 0x00872960
extern const u32 g_ContestPointsMin[6] = {0, 20, 40, 60, 80, 100};
// 0x00872978
extern const u32 g_ContestPointsMax[6] = {19, 39, 59, 79, 99, 100};

// the exhibition rooms of the insects in the museum (in .data; the id lists are filled up with 0xFF to a word)
// 0x0095414C
u8 s_InsectRoomIds0_0[8] = {
    item::INSECT_ID_COMMON_BUTTERFLY, item::INSECT_ID_YELLOW_BUTTERFLY, item::INSECT_ID_TIGER_BUTTERFLY,
    item::INSECT_ID_PEACOCK_BUTTERFLY, item::INSECT_ID_EMPEROR_BUTTERFLY, item::INSECT_ID_AGRIAS_BUTTERFLY,
    item::INSECT_ID_RAJA_B_BUTTERFLY, item::INSECT_ID_DUNG_BEETLE,
};
// 0x00954154
MuseumRoom s_InsectRoom0_0 = {8, s_InsectRoomIds0_0};
// 0x0095415C
u8 s_InsectRoomIds0_1[8] = {
    item::INSECT_ID_RED_DRAGONFLY, item::INSECT_ID_DARNER_DRAGONFLY, item::INSECT_ID_BANDED_DRAGONFLY,
    item::INSECT_ID_PONDSKATER, item::INSECT_ID_DIVING_BEETLE, item::INSECT_ID_WHARF_ROACH, item::INSECT_ID_HERMIT_CRAB,
    item::INSECT_ID_FIREFLY,
};
// 0x00954164
MuseumRoom s_InsectRoom0_1 = {8, s_InsectRoomIds0_1};
// 0x0095416C
u8 s_InsectRoomIds0_2[8] = {
    item::INSECT_ID_HONEYBEE, item::INSECT_ID_LONG_LOCUST, item::INSECT_ID_MIGRATORY_LOCUST,
    item::INSECT_ID_RICE_GRASSHOPPER, item::INSECT_ID_ORCHID_MANTIS, item::INSECT_ID_MOLE_CRICKET,
    item::INSECT_ID_LADYBUG, item::INSECT_ID_PILL_BUG,
};
// 0x00954174
MuseumRoom s_InsectRoom0_2 = {8, s_InsectRoomIds0_2};
// 0x0095417C
const MuseumRoom* s_InsectRooms0[3] = {&s_InsectRoom0_0, &s_InsectRoom0_1, &s_InsectRoom0_2};
// 0x00954188
MuseumRoomList s_InsectMuseumRoomList0 = {3, s_InsectRooms0};
// 0x00954190
u8 s_InsectRoomIds1_0[8] = {
    item::INSECT_ID_MOTH, item::INSECT_ID_MANTIS, item::INSECT_ID_SNAIL, item::INSECT_ID_GOLDEN_STAG,
    item::INSECT_ID_HORNED_HERCULES, item::INSECT_ID_MOSQUITO, 0xFF, 0xFF,
};
// 0x00954198
MuseumRoom s_InsectRoom1_0 = {6, s_InsectRoomIds1_0};
// 0x009541A0
u8 s_InsectRoomIds1_1[12] = {
    item::INSECT_ID_MONARCH_BUTTERFLY, item::INSECT_ID_LANTERN_FLY, item::INSECT_ID_WALKING_LEAF,
    item::INSECT_ID_FRUIT_BEETLE, item::INSECT_ID_SCARAB_BEETLE, item::INSECT_ID_JEWEL_BEETLE,
    item::INSECT_ID_MIYAMA_STAG, item::INSECT_ID_SAW_STAG, item::INSECT_ID_HOUSE_CENTIPEDE, 0xFF, 0xFF, 0xFF,
};
// 0x009541AC
MuseumRoom s_InsectRoom1_1 = {9, s_InsectRoomIds1_1};
// 0x009541B4
u8 s_InsectRoomIds1_2[12] = {
    item::INSECT_ID_BEE, item::INSECT_ID_PETALTAIL_DRAGONFLY, item::INSECT_ID_STINKBUG, item::INSECT_ID_WALKING_STICK,
    item::INSECT_ID_BAGWORM, item::INSECT_ID_TIGER_BEETLE, item::INSECT_ID_GIANT_STAG, item::INSECT_ID_RAINBOW_STAG,
    item::INSECT_ID_HORNED_DYNASTID, 0xFF, 0xFF, 0xFF,
};
// 0x009541C0
MuseumRoom s_InsectRoom1_2 = {9, s_InsectRoomIds1_2};
// 0x009541C8
const MuseumRoom* s_InsectRooms1[3] = {&s_InsectRoom1_0, &s_InsectRoom1_1, &s_InsectRoom1_2};
// 0x009541D4
MuseumRoomList s_InsectMuseumRoomList1 = {3, s_InsectRooms1};
// 0x009541DC
u8 s_InsectRoomIds2_0[8] = {
    item::INSECT_ID_BIRDWING_BUTTERFLY, item::INSECT_ID_CRICKET, item::INSECT_ID_BELL_CRICKET,
    item::INSECT_ID_GRASSHOPPER, item::INSECT_ID_FLY, item::INSECT_ID_CENTIPEDE, 0xFF, 0xFF,
};
// 0x009541E4
MuseumRoom s_InsectRoom2_0 = {6, s_InsectRoomIds2_0};
// 0x009541EC
u8 s_InsectRoomIds2_1[12] = {
    item::INSECT_ID_OAK_SILK_MOTH, item::INSECT_ID_BROWN_CICADA, item::INSECT_ID_GIANT_CICADA, item::INSECT_ID_ANT,
    item::INSECT_ID_VIOLIN_BEETLE, item::INSECT_ID_LONGHORN_BEETLE, item::INSECT_ID_HORNED_ATLAS,
    item::INSECT_ID_GOLIATH_BEETLE, item::INSECT_ID_FLEA, 0xFF, 0xFF, 0xFF,
};
// 0x009541F8
MuseumRoom s_InsectRoom2_1 = {9, s_InsectRoomIds2_1};
// 0x00954200
u8 s_InsectRoomIds2_2[12] = {
    item::INSECT_ID_ROBUST_CICADA, item::INSECT_ID_WALKER_CICADA, item::INSECT_ID_EVENING_CICADA,
    item::INSECT_ID_CICADA_SHELL, item::INSECT_ID_CYCLOMMATUS_STAG, item::INSECT_ID_HORNED_ELEPHANT,
    item::INSECT_ID_SPIDER, item::INSECT_ID_TARANTULA, item::INSECT_ID_SCORPION, 0xFF, 0xFF, 0xFF,
};
// 0x0095420C
MuseumRoom s_InsectRoom2_2 = {9, s_InsectRoomIds2_2};
// 0x00954214
const MuseumRoom* s_InsectRooms2[3] = {&s_InsectRoom2_0, &s_InsectRoom2_1, &s_InsectRoom2_2};
// 0x00954220
MuseumRoomList s_InsectMuseumRoomList2 = {3, s_InsectRooms2};
// 0x0095422C
const MuseumRoomList* g_InsectMuseumRoomLists[3] = {&s_InsectMuseumRoomList0, &s_InsectMuseumRoomList1, &s_InsectMuseumRoomList2};

