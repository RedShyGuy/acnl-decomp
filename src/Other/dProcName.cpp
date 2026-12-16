#include "Other/dProcMgr.h"

// the constants of the process classes (names after the process table 0x00954FD0 of the binary)
// 0x00887E30
extern const ProcName PROC_BS_ROOT = static_cast<ProcName>(0);
// 0x00887E32
extern const ProcName PROC_SC_STAGE = static_cast<ProcName>(1);
// 0x00887E34
extern const ProcName PROC_SC_STAGE_MINI_GAME_0 = static_cast<ProcName>(2);
// 0x00887E36
extern const ProcName PROC_SC_STAGE_MINI_GAME_1 = static_cast<ProcName>(3);
// 0x00887E38
extern const ProcName PROC_BS_MINI_GAME_0_BG = static_cast<ProcName>(4);
// 0x00887E3A
extern const ProcName PROC_BS_MINI_GAME_0_MGR = static_cast<ProcName>(5);
// 0x00887ED8
extern const ProcName PROC_BS_MINI_GAME_1_MGR = static_cast<ProcName>(84);
// 0x00887EDA
extern const ProcName PROC_BS_AUDIO_LOAD_SIGNAL = static_cast<ProcName>(85);
// 0x00887EDE
extern const ProcName PROC_BS_OUTDOOR_VIEW_MGR = static_cast<ProcName>(87);
// 0x00887EE0
extern const ProcName PROC_BS_BUOY_MGR = static_cast<ProcName>(88);
// 0x00887EE2
extern const ProcName PROC_BS_INDOOR_VIEW_MGR = static_cast<ProcName>(89);
// 0x00887EE4
extern const ProcName PROC_BS_TOUR_FIELD_RES_MGR = static_cast<ProcName>(90);
// 0x00887EE6
extern const ProcName PROC_BS_INDOOR_PLATE_MGR = static_cast<ProcName>(91);
// 0x00887EE8
extern const ProcName PROC_BS_ART_PLATE_MGR = static_cast<ProcName>(92);
// 0x00887EEA
extern const ProcName PROC_BS_FOSSIL_PLATE_MGR = static_cast<ProcName>(93);
// 0x00887EF2
extern const ProcName PROC_BS_FORTUNE_VIEW_MGR = static_cast<ProcName>(97);
// 0x00887EF4
extern const ProcName PROC_BS_CLUB_444_VIEW_MGR = static_cast<ProcName>(98);
// 0x00887EFA
extern const ProcName PROC_BS_CHAR_ROOM_VIEW_MGR = static_cast<ProcName>(101);
// 0x00887EFC
extern const ProcName PROC_BS_TOUR_MGR = static_cast<ProcName>(102);
// 0x00887EFE
extern const ProcName PROC_BS_BG_SE_MGR = static_cast<ProcName>(103);
// 0x00887F00
extern const ProcName PROC_BS_EVENT_MGR = static_cast<ProcName>(104);
// 0x00887F02
extern const ProcName PROC_AC_PLAYER = static_cast<ProcName>(105);
// 0x00887F04
extern const ProcName PROC_BS_PLAYER_MGR = static_cast<ProcName>(106);
// 0x00887F06
extern const ProcName PROC_BS_INDOOR_DOOR_SE = static_cast<ProcName>(107);
// 0x00887F08
extern const ProcName PROC_BS_STRC_MGR = static_cast<ProcName>(108);
// 0x00887F0C
extern const ProcName PROC_AC_STRC_POST = static_cast<ProcName>(110);
// 0x00887F18
extern const ProcName PROC_AC_STRC_TRAIN = static_cast<ProcName>(116);
// 0x00887F1C
extern const ProcName PROC_AC_STRC_BBS_BIRD = static_cast<ProcName>(118);
// 0x00887F26
extern const ProcName PROC_AC_STRC_DEMO_PIER = static_cast<ProcName>(123);
// 0x00887F2E
extern const ProcName PROC_AC_STRC_BOAT = static_cast<ProcName>(127);
// 0x00887F32
extern const ProcName PROC_AC_STRC_DOWNTOWN_ATT = static_cast<ProcName>(129);
// 0x00887F3A
extern const ProcName PROC_AC_STRC_DOWNTOWN_LAMP = static_cast<ProcName>(133);
// 0x00887F6C
extern const ProcName PROC_AC_HOME_TICKET_MACHINE = static_cast<ProcName>(158);
// 0x00887F6E
extern const ProcName PROC_BS_MY_DESIGN_EDIT_MODEL = static_cast<ProcName>(159);
// 0x00887F70
extern const ProcName PROC_BS_STRC_CATALOG = static_cast<ProcName>(160);
// 0x00887F72
extern const ProcName PROC_BS_FLAG = static_cast<ProcName>(161);
// 0x00887F76
extern const ProcName PROC_BS_OBJ_CONTROL = static_cast<ProcName>(163);
// 0x00887F78
extern const ProcName PROC_AC_VERSATILE_PLATE = static_cast<ProcName>(164);
// 0x00887F7A
extern const ProcName PROC_AC_VERSATILE_FLOW = static_cast<ProcName>(165);
// 0x00887F7C
extern const ProcName PROC_AC_ROBJ_TRAIN = static_cast<ProcName>(166);
// 0x00887F7E
extern const ProcName PROC_AC_ROBJ_COOLER_BOX = static_cast<ProcName>(167);
// 0x00887F80
extern const ProcName PROC_AC_BROCHURE_MSG = static_cast<ProcName>(168);
// 0x00888070
extern const ProcName PROC_AC_ROBJ_PROJECTOR = static_cast<ProcName>(172);
// 0x00888072
extern const ProcName PROC_AC_ROBJ_RAILWAY = static_cast<ProcName>(173);
// 0x00888074
extern const ProcName PROC_AC_ROBJ_GATE = static_cast<ProcName>(174);
// 0x00888076
extern const ProcName PROC_AC_ROBJ_SEWING_MACHINE = static_cast<ProcName>(175);
// 0x0088807A
extern const ProcName PROC_AC_ROBJ_SPEAKER = static_cast<ProcName>(177);
// 0x0088807E
extern const ProcName PROC_AC_ROBJ_POSTER = static_cast<ProcName>(179);
// 0x00888080
extern const ProcName PROC_AC_ROBJ_CATALOG_MACHINE = static_cast<ProcName>(180);
// 0x00888082
extern const ProcName PROC_AC_ROBJ_PERMA_MACHINE = static_cast<ProcName>(181);
// 0x00888084
extern const ProcName PROC_AC_ROBJ_RESET_CHAIR = static_cast<ProcName>(182);
// 0x00888086
extern const ProcName PROC_AC_ROBJ_RESET_TV = static_cast<ProcName>(183);
// 0x00888088
extern const ProcName PROC_AC_ROBJ_RESET_MACHINE = static_cast<ProcName>(184);
// 0x0088808A
extern const ProcName PROC_AC_ROBJ_LIVE_CHAIR = static_cast<ProcName>(185);
// 0x0088808C
extern const ProcName PROC_AC_ROBJ_PLAYER_SELECT = static_cast<ProcName>(186);
// 0x0088808E
extern const ProcName PROC_AC_FTR = static_cast<ProcName>(187);
// 0x00888090
extern const ProcName PROC_AC_FTR_LOOP = static_cast<ProcName>(188);
// 0x00888092
extern const ProcName PROC_AC_FTR_TRIGGER = static_cast<ProcName>(189);
// 0x00888094
extern const ProcName PROC_AC_FTR_LOOP_TRIGGER = static_cast<ProcName>(190);
// 0x00888096
extern const ProcName PROC_AC_FTR_SWITCH = static_cast<ProcName>(191);
// 0x00888098
extern const ProcName PROC_AC_FTR_SWITCH_2 = static_cast<ProcName>(192);
// 0x0088809A
extern const ProcName PROC_AC_FTR_FLIP = static_cast<ProcName>(193);
// 0x0088809C
extern const ProcName PROC_AC_FTR_2_WAY = static_cast<ProcName>(194);
// 0x0088809E
extern const ProcName PROC_AC_FTR_FLIP_SWITCH = static_cast<ProcName>(195);
// 0x008880A0
extern const ProcName PROC_AC_FTR_FIRE_WATER = static_cast<ProcName>(196);
// 0x008880A2
extern const ProcName PROC_AC_FTR_CHAIR = static_cast<ProcName>(197);
// 0x008880A4
extern const ProcName PROC_AC_FTR_BED = static_cast<ProcName>(198);
// 0x008880A6
extern const ProcName PROC_AC_FTR_CHEST = static_cast<ProcName>(199);
// 0x008880A8
extern const ProcName PROC_AC_FTR_AUDIO = static_cast<ProcName>(200);
// 0x008880AA
extern const ProcName PROC_AC_FTR_TV = static_cast<ProcName>(201);
// 0x008880AC
extern const ProcName PROC_AC_FTR_TV_FLIP = static_cast<ProcName>(202);
// 0x008880AE
extern const ProcName PROC_AC_FTR_HANIWA = static_cast<ProcName>(203);
// 0x008880B0
extern const ProcName PROC_AC_FTR_KILLER = static_cast<ProcName>(204);
// 0x008880B2
extern const ProcName PROC_AC_FTR_CLOTH = static_cast<ProcName>(205);
// 0x008880B4
extern const ProcName PROC_AC_FTR_MY_DESIGN_OBJECT = static_cast<ProcName>(206);
// 0x008880B6
extern const ProcName PROC_AC_FTR_INSTRUMENT = static_cast<ProcName>(207);
// 0x008880B8
extern const ProcName PROC_AC_FTR_UMBRELLA = static_cast<ProcName>(208);
// 0x008880BA
extern const ProcName PROC_AC_FTR_ONLY_CATALOG = static_cast<ProcName>(209);
// 0x008880BC
extern const ProcName PROC_AC_FTR_STAND = static_cast<ProcName>(210);
// 0x008880BE
extern const ProcName PROC_AC_FTR_PIG_BANK = static_cast<ProcName>(211);
// 0x008880C0
extern const ProcName PROC_AC_FTR_CLOCK = static_cast<ProcName>(212);
// 0x008880C2
extern const ProcName PROC_AC_FTR_CLOCK_DIGITAL = static_cast<ProcName>(213);
// 0x008880C4
extern const ProcName PROC_AC_FTR_PUSHCART = static_cast<ProcName>(214);
// 0x008880C6
extern const ProcName PROC_AC_FTR_COMPASS = static_cast<ProcName>(215);
// 0x008880C8
extern const ProcName PROC_AC_FTR_METRONOME = static_cast<ProcName>(216);
// 0x008880CA
extern const ProcName PROC_AC_FTR_MONITOR = static_cast<ProcName>(217);
// 0x008880CC
extern const ProcName PROC_AC_FTR_CHIRP = static_cast<ProcName>(218);
// 0x008880CE
extern const ProcName PROC_AC_FTR_TELEPHONE = static_cast<ProcName>(219);
// 0x008880D0
extern const ProcName PROC_AC_FTR_ATM = static_cast<ProcName>(220);
// 0x008880D2
extern const ProcName PROC_AC_FTR_BARLEY = static_cast<ProcName>(221);
// 0x008880D4
extern const ProcName PROC_AC_FTR_ROLLER = static_cast<ProcName>(222);
// 0x008880D6
extern const ProcName PROC_AC_FTR_REMAKE_ORGEL = static_cast<ProcName>(223);
// 0x008880D8
extern const ProcName PROC_AC_FTR_THEREMIN = static_cast<ProcName>(224);
// 0x008880DA
extern const ProcName PROC_AC_FTR_BROMIDE = static_cast<ProcName>(225);
// 0x008880DC
extern const ProcName PROC_AC_FTR_MUSIC_JACKET = static_cast<ProcName>(226);
// 0x008880DE
extern const ProcName PROC_AC_FTR_TRASH_BOX = static_cast<ProcName>(227);
// 0x008880E0
extern const ProcName PROC_AC_FTR_HOUSE_PARTS = static_cast<ProcName>(228);
// 0x008880E2
extern const ProcName PROC_AC_FTR_MANNEQUIN = static_cast<ProcName>(229);
// 0x008880E4
extern const ProcName PROC_AC_FTR_MINI_GAME_3DS = static_cast<ProcName>(230);
// 0x008880E6
extern const ProcName PROC_AC_FTR_MINI_GAME_WII_U = static_cast<ProcName>(231);
// 0x008880E8
extern const ProcName PROC_AC_FTR_MANUAL_BOOK = static_cast<ProcName>(232);
// 0x008880EA
extern const ProcName PROC_AC_FTR_YUTARO_LAMP = static_cast<ProcName>(233);
// 0x008880EC
extern const ProcName PROC_AC_FTR_TROPHY = static_cast<ProcName>(234);
// 0x008880EE
extern const ProcName PROC_AC_FTR_GOSSIP_STONE = static_cast<ProcName>(235);
// 0x008880F0
extern const ProcName PROC_AC_OBJ_WALL_HANG_BACK = static_cast<ProcName>(236);
// 0x008880F2
extern const ProcName PROC_AC_OBJ_WALL_HANG_UNIT_CURSOR = static_cast<ProcName>(237);
// 0x008880F4
extern const ProcName PROC_BS_FTR_MGR = static_cast<ProcName>(238);
// 0x008880F6
extern const ProcName PROC_BS_TOUR_BALLOON_MGR = static_cast<ProcName>(239);
// 0x008880F8
extern const ProcName PROC_BS_VILLAGE_BALLOON_MGR = static_cast<ProcName>(240);
// 0x008880FE
extern const ProcName PROC_BS_FOG_MGR = static_cast<ProcName>(243);
// 0x00888100
extern const ProcName PROC_BS_ESCAPE_FOG_MGR = static_cast<ProcName>(244);
// 0x00888102
extern const ProcName PROC_BS_LIGHT_MGR = static_cast<ProcName>(245);
// 0x00888104
extern const ProcName PROC_BS_LIGHT_AMBIENT = static_cast<ProcName>(246);
// 0x00888106
extern const ProcName PROC_BS_LIGHT_AMBIENT_FIX = static_cast<ProcName>(247);
// 0x00888108
extern const ProcName PROC_BS_LIGHT_AMBIENT_FIX_DEMO = static_cast<ProcName>(248);
// 0x0088810A
extern const ProcName PROC_BS_LIGHT_DIFFUSE_IN_OBJ = static_cast<ProcName>(249);
// 0x0088810C
extern const ProcName PROC_BS_LIGHT_DIFFUSE_IN_BG = static_cast<ProcName>(250);
// 0x0088810E
extern const ProcName PROC_BS_LIGHT_DIFFUSE_OUT_OBJ = static_cast<ProcName>(251);
// 0x00888110
extern const ProcName PROC_BS_LIGHT_DIFFUSE_OUT_BG = static_cast<ProcName>(252);
// 0x00888112
extern const ProcName PROC_BS_LIGHT_FIX_DEMO = static_cast<ProcName>(253);
// 0x00888114
extern const ProcName PROC_BS_LIGHT_FIX_PARAM = static_cast<ProcName>(254);
// 0x00888116
extern const ProcName PROC_BS_LIGHT_HEMI_SPHERE_FIX = static_cast<ProcName>(256);
// 0x00888118
extern const ProcName PROC_BS_LIGHT_HEMI_SPHERE_FIX_DEMO = static_cast<ProcName>(257);
// 0x0088811A
extern const ProcName PROC_BS_LIGHT_HEMI_SPHERE_IN = static_cast<ProcName>(258);
// 0x0088811C
extern const ProcName PROC_BS_LIGHT_HEMI_SPHERE_OUT = static_cast<ProcName>(259);
// 0x0088811E
extern const ProcName PROC_BS_LIGHT_POINT_FIX = static_cast<ProcName>(260);
// 0x00888120
extern const ProcName PROC_BS_LIGHT_DIFFUSE_CATALOG = static_cast<ProcName>(261);
// 0x00888122
extern const ProcName PROC_BS_LIGHT_AMBIENT_CATALOG = static_cast<ProcName>(262);
// 0x00888124
extern const ProcName PROC_BS_LIGHT_HEMI_SPHERE_CATALOG = static_cast<ProcName>(263);
// 0x00888126
extern const ProcName PROC_BS_LIGHT_DIFFUSE_CLUB = static_cast<ProcName>(264);
// 0x00888128
extern const ProcName PROC_BS_LIGHT_AMBIENT_CLUB = static_cast<ProcName>(265);
// 0x0088812A
extern const ProcName PROC_BS_LIGHT_HEMI_SPHERE_CLUB = static_cast<ProcName>(266);
// 0x0088812C
extern const ProcName PROC_BS_LIGHT_DIFFUSE_SHOWROOM = static_cast<ProcName>(267);
// 0x0088812E
extern const ProcName PROC_BS_LIGHT_HEMI_SPHERE_SHOWROOM = static_cast<ProcName>(268);
// 0x00888130
extern const ProcName PROC_BS_LIGHT_DIFFUSE_DARKROOM = static_cast<ProcName>(269);
// 0x00888132
extern const ProcName PROC_BS_LIGHT_HEMI_SPHERE_DARKROOM = static_cast<ProcName>(270);
// 0x00888134
extern const ProcName PROC_BS_AMIIBO_CAMERA = static_cast<ProcName>(271);
// 0x00888136
extern const ProcName PROC_BS_AMIIBO_PHOTO_MGR = static_cast<ProcName>(272);
// 0x00888138
extern const ProcName PROC_BS_MENU_AMIIBO_SHUTTER = static_cast<ProcName>(273);
// 0x0088813A
extern const ProcName PROC_BS_VRBOX_SKY = static_cast<ProcName>(274);
// 0x00888146
extern const ProcName PROC_BS_FIREWORK_MGR = static_cast<ProcName>(280);
// 0x00888148
extern const ProcName PROC_BS_SHOOTING_STAR_MGR = static_cast<ProcName>(281);
// 0x0088814A
extern const ProcName PROC_BS_THUNDER_MGR = static_cast<ProcName>(282);
// 0x0088814C
extern const ProcName PROC_BS_WEATHER_RAIN = static_cast<ProcName>(283);
// 0x0088814E
extern const ProcName PROC_BS_WEATHER_SNOW = static_cast<ProcName>(284);
// 0x00888150
extern const ProcName PROC_BS_WEATHER_SAKURA = static_cast<ProcName>(285);
// 0x00888152
extern const ProcName PROC_BS_WEATHER_PAPER = static_cast<ProcName>(286);
// 0x00888154
extern const ProcName PROC_BS_INSECT_FIELD_MGR = static_cast<ProcName>(287);
// 0x00888156
extern const ProcName PROC_BS_INSECT_MUSEUM_MGR = static_cast<ProcName>(288);
// 0x00888158
extern const ProcName PROC_BS_FISH_FIELD_MGR = static_cast<ProcName>(289);
// 0x0088815A
extern const ProcName PROC_BS_FISH_MUSEUM_MGR = static_cast<ProcName>(290);
// 0x0088815C
extern const ProcName PROC_BS_SEALIFE_MUSEUM_MGR = static_cast<ProcName>(291);
// 0x0088815E
extern const ProcName PROC_BS_SHOW_MGR = static_cast<ProcName>(292);
// 0x00888216
extern const ProcName PROC_AC_OBJECT_SHOW = static_cast<ProcName>(384);
// 0x00888218
extern const ProcName PROC_BS_COCKROACH_MGR = static_cast<ProcName>(385);
// 0x0088821A
extern const ProcName PROC_AC_COCKROACH = static_cast<ProcName>(386);
// 0x0088821C
extern const ProcName PROC_BS_PIKO_HAN_OBJ_MGR = static_cast<ProcName>(387);
// 0x0088821E
extern const ProcName PROC_AC_PIKO_HAN_OBJ = static_cast<ProcName>(388);
// 0x00888222
extern const ProcName PROC_BS_NPC_MGR = static_cast<ProcName>(390);
// 0x00888224
extern const ProcName PROC_AC_NPC_DEMO_DOLL = static_cast<ProcName>(391);
// 0x00888226
extern const ProcName PROC_AC_NPC_DEMO_DOLL_SP = static_cast<ProcName>(392);
// 0x00888236
extern const ProcName PROC_AC_NPC_IN = static_cast<ProcName>(401);
// 0x00888238
extern const ProcName PROC_AC_NPC_OUT = static_cast<ProcName>(402);
// 0x0088823A
extern const ProcName PROC_AC_NPC_PLAYER_GHOST = static_cast<ProcName>(403);
// 0x0088823C
extern const ProcName PROC_AC_NPC_DT = static_cast<ProcName>(404);
// 0x00888240
extern const ProcName PROC_AC_NPC_SP_ASAMI = static_cast<ProcName>(406);
// 0x00888242
extern const ProcName PROC_AC_NPC_SP_BERLINA = static_cast<ProcName>(407);
// 0x00888244
extern const ProcName PROC_AC_NPC_SP_CAFE_TALK = static_cast<ProcName>(408);
// 0x00888246
extern const ProcName PROC_AC_NPC_SP_CLEANING = static_cast<ProcName>(409);
// 0x00888248
extern const ProcName PROC_AC_NPC_SP_CLEANING_VISIT = static_cast<ProcName>(410);
// 0x0088824A
extern const ProcName PROC_AC_NPC_SP_DJKK = static_cast<ProcName>(411);
// 0x0088824C
extern const ProcName PROC_AC_NPC_SP_DREAM = static_cast<ProcName>(412);
// 0x0088824E
extern const ProcName PROC_AC_NPC_SP_EXHIBITION_IN = static_cast<ProcName>(413);
// 0x00888252
extern const ProcName PROC_AC_NPC_SP_FORTUNETELLER = static_cast<ProcName>(415);
// 0x00888254
extern const ProcName PROC_AC_NPC_SP_FRANKRIN = static_cast<ProcName>(416);
// 0x00888256
extern const ProcName PROC_AC_NPC_SP_FUTA = static_cast<ProcName>(417);
// 0x00888258
extern const ProcName PROC_AC_NPC_SP_GRACE_OUT = static_cast<ProcName>(418);
// 0x0088825A
extern const ProcName PROC_AC_NPC_SP_HONMA = static_cast<ProcName>(419);
// 0x0088825C
extern const ProcName PROC_AC_NPC_SP_KAPPEIS_KID_ONE = static_cast<ProcName>(420);
// 0x0088825E
extern const ProcName PROC_AC_NPC_SP_JINGLE = static_cast<ProcName>(421);
// 0x00888260
extern const ProcName PROC_AC_NPC_SP_JONNY = static_cast<ProcName>(422);
// 0x00888262
extern const ProcName PROC_AC_NPC_SP_RACKETSAN_IN = static_cast<ProcName>(423);
// 0x00888264
extern const ProcName PROC_AC_NPC_SP_RAKOSUKE = static_cast<ProcName>(424);
// 0x00888266
extern const ProcName PROC_AC_NPC_SP_RESETSAN = static_cast<ProcName>(425);
// 0x00888268
extern const ProcName PROC_AC_NPC_SP_RESETSAN_IN = static_cast<ProcName>(426);
// 0x0088826A
extern const ProcName PROC_AC_NPC_SP_ROLLAN = static_cast<ProcName>(427);
// 0x0088826C
extern const ProcName PROC_AC_NPC_SP_PALLONCINO = static_cast<ProcName>(428);
// 0x0088826E
extern const ProcName PROC_AC_NPC_SP_KABURIBA = static_cast<ProcName>(429);
// 0x00888270
extern const ProcName PROC_AC_NPC_SP_KAPPEI = static_cast<ProcName>(430);
// 0x00888272
extern const ProcName PROC_AC_NPC_SP_KAMEYAMA = static_cast<ProcName>(431);
// 0x00888274
extern const ProcName PROC_AC_NPC_SP_KAMEYAMA_TENT = static_cast<ProcName>(432);
// 0x00888276
extern const ProcName PROC_AC_NPC_SP_KOTOBUKI_ANNOUNCE = static_cast<ProcName>(433);
// 0x00888278
extern const ProcName PROC_AC_NPC_SP_KOTOBUKI_HIDE_AND_SEEK = static_cast<ProcName>(434);
// 0x0088827A
extern const ProcName PROC_AC_NPC_SP_KOTOBUKI_FLOWER = static_cast<ProcName>(435);
// 0x0088827C
extern const ProcName PROC_AC_NPC_SP_KOTOBUKI_FISH = static_cast<ProcName>(436);
// 0x0088827E
extern const ProcName PROC_AC_NPC_SP_KOTOBUKI_INSECT = static_cast<ProcName>(437);
// 0x00888280
extern const ProcName PROC_AC_NPC_SP_KOTOBUKI_BALLOON = static_cast<ProcName>(438);
// 0x00888282
extern const ProcName PROC_AC_NPC_SP_KOTOBUKI_BORROWING_RACE = static_cast<ProcName>(439);
// 0x00888284
extern const ProcName PROC_AC_NPC_SP_KOTOBUKI_DIVING = static_cast<ProcName>(440);
// 0x00888286
extern const ProcName PROC_AC_NPC_SP_KOTOBUKI_FOSSIL_DIG = static_cast<ProcName>(441);
// 0x00888288
extern const ProcName PROC_AC_NPC_SP_KOTOBUKI_MAZE = static_cast<ProcName>(442);
// 0x0088828A
extern const ProcName PROC_AC_NPC_SP_KOTOBUKI_MINING = static_cast<ProcName>(443);
// 0x0088828C
extern const ProcName PROC_AC_NPC_SP_KOTOBUKI_PIKO_HAN = static_cast<ProcName>(444);
// 0x0088828E
extern const ProcName PROC_AC_NPC_SP_KOTOBUKI_TREASURE_HUNT = static_cast<ProcName>(445);
// 0x00888290
extern const ProcName PROC_AC_NPC_SP_MAIKO = static_cast<ProcName>(446);
// 0x00888292
extern const ProcName PROC_AC_NPC_SP_MASTER = static_cast<ProcName>(447);
// 0x00888294
extern const ProcName PROC_AC_NPC_SP_MYSTERY_CAT = static_cast<ProcName>(448);
// 0x00888296
extern const ProcName PROC_AC_NPC_SP_PRE_SISYO = static_cast<ProcName>(449);
// 0x00888298
extern const ProcName PROC_AC_NPC_SP_PL_SELECT = static_cast<ProcName>(450);
// 0x0088829A
extern const ProcName PROC_AC_NPC_SP_PROLOGUE_TANUKICHI = static_cast<ProcName>(451);
// 0x0088829C
extern const ProcName PROC_AC_NPC_SP_SECRETARY_EVENT = static_cast<ProcName>(452);
// 0x0088829E
extern const ProcName PROC_AC_NPC_SP_SECRETARY_GP_EVENT = static_cast<ProcName>(453);
// 0x008882A0
extern const ProcName PROC_AC_NPC_SP_SECRETARY_IN = static_cast<ProcName>(454);
// 0x008882A2
extern const ProcName PROC_AC_NPC_SP_SECRETARY_OUT = static_cast<ProcName>(455);
// 0x008882A4
extern const ProcName PROC_AC_NPC_SP_SECRETARY_PLANT_TREE = static_cast<ProcName>(456);
// 0x008882A6
extern const ProcName PROC_AC_NPC_SP_SECRETARY_P_WORKS = static_cast<ProcName>(457);
// 0x008882A8
extern const ProcName PROC_AC_NPC_SP_SECRETARY_CEREMONY = static_cast<ProcName>(458);
// 0x008882AA
extern const ProcName PROC_AC_NPC_SP_SECRETARY_ANNIVERSARY = static_cast<ProcName>(459);
// 0x008882B2
extern const ProcName PROC_AC_NPC_SP_SISYO = static_cast<ProcName>(464);
// 0x008882B4
extern const ProcName PROC_AC_NPC_SP_STATION_MASTER = static_cast<ProcName>(465);
// 0x008882B6
extern const ProcName PROC_AC_NPC_SP_TOTAKEKE = static_cast<ProcName>(466);
// 0x008882B8
extern const ProcName PROC_AC_NPC_SP_TRAIN = static_cast<ProcName>(467);
// 0x008882BA
extern const ProcName PROC_AC_NPC_SP_PERIO_NORMAL = static_cast<ProcName>(468);
// 0x008882BC
extern const ProcName PROC_AC_NPC_SP_PERIO_SPECIAL = static_cast<ProcName>(469);
// 0x008882BE
extern const ProcName PROC_AC_NPC_SP_PERIO_TUTORIAL = static_cast<ProcName>(470);
// 0x008882C0
extern const ProcName PROC_AC_NPC_SP_PERIO_WARNING = static_cast<ProcName>(471);
// 0x008882C2
extern const ProcName PROC_AC_NPC_SP_PERIKO = static_cast<ProcName>(472);
// 0x008882C4
extern const ProcName PROC_AC_NPC_SP_PERIMI = static_cast<ProcName>(473);
// 0x008882C6
extern const ProcName PROC_AC_NPC_SP_PUMPKING = static_cast<ProcName>(474);
// 0x008882C8
extern const ProcName PROC_AC_NPC_SP_PUMPKING_PRE = static_cast<ProcName>(475);
// 0x008882CA
extern const ProcName PROC_AC_NPC_SP_PYONTAROU = static_cast<ProcName>(476);
// 0x008882CC
extern const ProcName PROC_AC_NPC_SP_UOMASA = static_cast<ProcName>(477);
// 0x008882CE
extern const ProcName PROC_AC_NPC_SP_UOMASA_TENT = static_cast<ProcName>(478);
// 0x008882D0
extern const ProcName PROC_AC_NPC_SP_SHOP_CATHERINE = static_cast<ProcName>(479);
// 0x008882D2
extern const ProcName PROC_AC_NPC_SP_SHOP_CAMP = static_cast<ProcName>(480);
// 0x008882D4
extern const ProcName PROC_AC_NPC_SP_SHOP_FUKO = static_cast<ProcName>(481);
// 0x008882D6
extern const ProcName PROC_AC_NPC_SP_SHOP_GRACE = static_cast<ProcName>(482);
// 0x008882D8
extern const ProcName PROC_AC_NPC_SP_SHOP_ISLAND = static_cast<ProcName>(483);
// 0x008882DA
extern const ProcName PROC_AC_NPC_SP_SHOP_KINUYO = static_cast<ProcName>(484);
// 0x008882DC
extern const ProcName PROC_AC_NPC_SP_SHOP_KATE = static_cast<ProcName>(485);
// 0x008882DE
extern const ProcName PROC_AC_NPC_SP_SHOP_GARDENING = static_cast<ProcName>(486);
// 0x008882E0
extern const ProcName PROC_AC_NPC_SP_SHOP_POLICE_A = static_cast<ProcName>(487);
// 0x008882E2
extern const ProcName PROC_AC_NPC_SP_SHOP_POLICE_B = static_cast<ProcName>(488);
// 0x008882E4
extern const ProcName PROC_AC_NPC_SP_SHOP_RECYCLE = static_cast<ProcName>(489);
// 0x008882E6
extern const ProcName PROC_AC_NPC_SP_SHOP_REMAKE = static_cast<ProcName>(490);
// 0x008882E8
extern const ProcName PROC_AC_NPC_SP_SHOP_SHOES = static_cast<ProcName>(491);
// 0x008882EA
extern const ProcName PROC_AC_NPC_SP_SHOP_TANUKICHI = static_cast<ProcName>(492);
// 0x008882EC
extern const ProcName PROC_AC_NPC_SP_SHOP_TUBUKICHI = static_cast<ProcName>(493);
// 0x008882EE
extern const ProcName PROC_AC_NPC_SP_SHOP_MAMEKICHI = static_cast<ProcName>(494);
// 0x008882F0
extern const ProcName PROC_AC_NPC_SP_SHOP_TUNEKICHI = static_cast<ProcName>(495);
// 0x008882F2
extern const ProcName PROC_AC_NPC_SP_TUNEKICHI_EVENT = static_cast<ProcName>(496);
// 0x008882F4
extern const ProcName PROC_AC_NPC_SP_TOUR_DESK = static_cast<ProcName>(497);
// 0x008882F8
extern const ProcName PROC_AC_NPC_SP_YUTAROU_VISIT = static_cast<ProcName>(499);
// 0x008882FA
extern const ProcName PROC_AC_NPC_SP_TAKUMI_REAL_ESTATE = static_cast<ProcName>(500);
// 0x008882FC
extern const ProcName PROC_AC_NPC_SP_MANUAL_IMPORT = static_cast<ProcName>(501);
// 0x008882FE
extern const ProcName PROC_AC_NPC_SP_SECRETARY_TAKUMI_IMPORT = static_cast<ProcName>(502);
// 0x00888300
extern const ProcName PROC_AC_NPC_SP_SENIOR_TAKUMI_IMPORT = static_cast<ProcName>(503);
// 0x00888302
extern const ProcName PROC_AC_NPC_SP_SECRETARY_UPDATE_TRAIN = static_cast<ProcName>(504);
// 0x00888306
extern const ProcName PROC_AC_NPC_SP_EXCHANGE_MASTER = static_cast<ProcName>(506);
// 0x00888308
extern const ProcName PROC_AC_NPC_SP_EXCHANGE_RESET = static_cast<ProcName>(507);
// 0x00888310
extern const ProcName PROC_AC_NPC_AUTO_CAMP_OUT = static_cast<ProcName>(511);
// 0x00888312
extern const ProcName PROC_BS_AUTO_CAMP_BIRD_MGR = static_cast<ProcName>(512);
// 0x00888318
extern const ProcName PROC_BS_SNOW_BALL_MGR = static_cast<ProcName>(515);
// 0x0088831A
extern const ProcName PROC_AC_SNOW_BALL = static_cast<ProcName>(516);
// 0x0088831C
extern const ProcName PROC_BS_GENERAL_OBJ = static_cast<ProcName>(517);
// 0x0088831E
extern const ProcName PROC_BS_CAFE_CUP_IN = static_cast<ProcName>(518);
// 0x00888320
extern const ProcName PROC_AC_PHOTO_MGR = static_cast<ProcName>(519);
// 0x00888322
extern const ProcName PROC_BS_GROW_UP = static_cast<ProcName>(520);
// 0x00888324
extern const ProcName PROC_BS_CFL = static_cast<ProcName>(521);
// 0x00888326
extern const ProcName PROC_SC_BOOT = static_cast<ProcName>(522);
// 0x00888328
extern const ProcName PROC_SCRIPT_BASE = static_cast<ProcName>(523);
// 0x0088832A
extern const ProcName PROC_FONT_BASE = static_cast<ProcName>(524);
// 0x0088832C
extern const ProcName PROC_PHOTO_BS_INVOKE = static_cast<ProcName>(525);
// 0x0088832E
extern const ProcName PROC_BS_CAMERA = static_cast<ProcName>(526);
// 0x00888330
extern const ProcName PROC_BS_SHADOW_VIEW_MGR = static_cast<ProcName>(527);
// 0x00888332
extern const ProcName PROC_BS_SHADOW_MAP_MGR = static_cast<ProcName>(528);
// 0x00888334
extern const ProcName PROC_BS_OBJ_CHECK_MGR = static_cast<ProcName>(529);
// 0x00888336
extern const ProcName PROC_BS_TITLE = static_cast<ProcName>(530);
// 0x00888338
extern const ProcName PROC_BS_NAME_WINDOW = static_cast<ProcName>(531);
// 0x0088833A
extern const ProcName PROC_BS_SV_MGR = static_cast<ProcName>(532);
// 0x0088833C
extern const ProcName PROC_BS_MENU_MGR = static_cast<ProcName>(533);
// 0x0088833E
extern const ProcName PROC_BS_HAND_CURSOR = static_cast<ProcName>(534);
// 0x00888340
extern const ProcName PROC_BS_MENU_MAIN = static_cast<ProcName>(535);
// 0x00888342
extern const ProcName PROC_BS_MENU_TAB = static_cast<ProcName>(536);
// 0x00888344
extern const ProcName PROC_BS_MENU_MAP = static_cast<ProcName>(537);
// 0x00888346
extern const ProcName PROC_BS_MENU_MAP_VILLAGE = static_cast<ProcName>(538);
// 0x00888348
extern const ProcName PROC_BS_MENU_MAP_SELECT = static_cast<ProcName>(539);
// 0x0088834A
extern const ProcName PROC_BS_MENU_MAP_ISLAND = static_cast<ProcName>(540);
// 0x0088834C
extern const ProcName PROC_BS_MENU_MAP_LOBBY = static_cast<ProcName>(541);
// 0x0088834E
extern const ProcName PROC_BS_MENU_MAP_SHOPPING_STREET = static_cast<ProcName>(542);
// 0x00888350
extern const ProcName PROC_BS_MENU_MAP_MODEL_HOME = static_cast<ProcName>(543);
// 0x00888352
extern const ProcName PROC_BS_MENU_ITEM = static_cast<ProcName>(544);
// 0x00888354
extern const ProcName PROC_BS_MENU_BOOK = static_cast<ProcName>(545);
// 0x00888356
extern const ProcName PROC_BS_MENU_MY_DESIGN = static_cast<ProcName>(546);
// 0x00888358
extern const ProcName PROC_BS_MENU_MY_DESIGN_SELECT = static_cast<ProcName>(547);
// 0x0088835A
extern const ProcName PROC_BS_MENU_MY_DESIGN_KEEP = static_cast<ProcName>(548);
// 0x0088835C
extern const ProcName PROC_BS_MENU_PASSPORT = static_cast<ProcName>(549);
// 0x0088835E
extern const ProcName PROC_BS_MENU_PASSPORT_FOR_FRIEND = static_cast<ProcName>(550);
// 0x00888360
extern const ProcName PROC_BS_MENU_PASSPORT_FOR_GHOST = static_cast<ProcName>(551);
// 0x00888362
extern const ProcName PROC_BS_MENU_PASSPORT_FOR_PHOTO = static_cast<ProcName>(552);
// 0x00888364
extern const ProcName PROC_BS_TIME_BEL_WINDOW = static_cast<ProcName>(553);
// 0x00888366
extern const ProcName PROC_BS_MENU_ITEM_CHANGE = static_cast<ProcName>(554);
// 0x00888368
extern const ProcName PROC_BS_MENU_ITEM_SELECT = static_cast<ProcName>(555);
// 0x0088836A
extern const ProcName PROC_BS_MENU_ITEM_MANNEQUIN = static_cast<ProcName>(556);
// 0x0088836C
extern const ProcName PROC_BS_MENU_SETUP_TIME = static_cast<ProcName>(557);
// 0x0088836E
extern const ProcName PROC_BS_MENU_ATM = static_cast<ProcName>(558);
// 0x00888370
extern const ProcName PROC_BS_MENU_NUMBER_INPUT = static_cast<ProcName>(559);
// 0x00888372
extern const ProcName PROC_BS_MENU_CHEST = static_cast<ProcName>(560);
// 0x00888374
extern const ProcName PROC_BS_MENU_COOLBOX = static_cast<ProcName>(561);
// 0x00888376
extern const ProcName PROC_BS_MENU_RENTAL_HANIWA = static_cast<ProcName>(562);
// 0x00888378
extern const ProcName PROC_BS_MENU_SEND_MAIL_LAND = static_cast<ProcName>(563);
// 0x0088837A
extern const ProcName PROC_BS_MENU_SEND_MAIL_ME = static_cast<ProcName>(564);
// 0x0088837C
extern const ProcName PROC_BS_MENU_MAILBOX = static_cast<ProcName>(565);
// 0x0088837E
extern const ProcName PROC_BS_MENU_MAIL_SELECT = static_cast<ProcName>(566);
// 0x00888380
extern const ProcName PROC_BS_MENU_LETTER = static_cast<ProcName>(567);
// 0x00888382
extern const ProcName PROC_BS_MENU_LETTER_EDITER = static_cast<ProcName>(568);
// 0x00888384
extern const ProcName PROC_BS_MENU_LETTER_STOCK = static_cast<ProcName>(569);
// 0x00888386
extern const ProcName PROC_BS_MENU_LETTER_MGR = static_cast<ProcName>(570);
// 0x00888388
extern const ProcName PROC_BS_MENU_BBS_EDITER = static_cast<ProcName>(571);
// 0x0088838A
extern const ProcName PROC_BS_MENU_BBS_MGR = static_cast<ProcName>(572);
// 0x0088838C
extern const ProcName PROC_BS_MENU_BULLETIN_BOARD = static_cast<ProcName>(573);
// 0x0088838E
extern const ProcName PROC_BS_SKB = static_cast<ProcName>(574);
// 0x00888390
extern const ProcName PROC_BS_MENU_CHAT = static_cast<ProcName>(575);
// 0x00888392
extern const ProcName PROC_BS_BALLOON_CHAT = static_cast<ProcName>(576);
// 0x00888394
extern const ProcName PROC_BS_TELOP = static_cast<ProcName>(577);
// 0x00888396
extern const ProcName PROC_BS_MENU_AUDIO_PLAYER_MGR = static_cast<ProcName>(578);
// 0x00888398
extern const ProcName PROC_BS_MENU_AUDIO_PLAYER = static_cast<ProcName>(579);
// 0x0088839A
extern const ProcName PROC_BS_MENU_BEST_FRIEND_REGISTER = static_cast<ProcName>(580);
// 0x0088839C
extern const ProcName PROC_BS_MENU_SANTA_BAG_VIEW = static_cast<ProcName>(581);
// 0x0088839E
extern const ProcName PROC_BS_MENU_SANTA_BAG_SELECT = static_cast<ProcName>(582);
// 0x008883A0
extern const ProcName PROC_BS_MENU_BINGO_CARD = static_cast<ProcName>(583);
// 0x008883A2
extern const ProcName PROC_BS_MENU_EXPLAIN_PLATE = static_cast<ProcName>(584);
// 0x008883A4
extern const ProcName PROC_BS_MENU_INPUT_COMMENT = static_cast<ProcName>(585);
// 0x008883A6
extern const ProcName PROC_BS_MENU_BORROW_THING_LIST = static_cast<ProcName>(586);
// 0x008883A8
extern const ProcName PROC_BS_MENU_SIGN_LIST = static_cast<ProcName>(587);
// 0x008883AA
extern const ProcName PROC_BS_MENU_CREDIT = static_cast<ProcName>(588);
// 0x008883AC
extern const ProcName PROC_BS_MENU_WHAT_TREE_IS_THIS_TREE = static_cast<ProcName>(589);
// 0x008883AE
extern const ProcName PROC_BS_MENU_BEST_FRIEND_LIST_MGR = static_cast<ProcName>(590);
// 0x008883B0
extern const ProcName PROC_BS_MENU_BEST_FRIEND_LIST = static_cast<ProcName>(591);
// 0x008883B2
extern const ProcName PROC_BS_MENU_FRIEND_CHAT = static_cast<ProcName>(592);
// 0x008883B4
extern const ProcName PROC_BS_MENU_FRIEND_CHAT_LOG = static_cast<ProcName>(593);
// 0x008883B6
extern const ProcName PROC_BS_MENU_ROOM_LIGHT_SWITCH = static_cast<ProcName>(594);
// 0x008883B8
extern const ProcName PROC_BS_TRIP_LIST = static_cast<ProcName>(595);
// 0x008883BA
extern const ProcName PROC_BS_MENU_MII_SELECT = static_cast<ProcName>(596);
// 0x008883BC
extern const ProcName PROC_BS_MENU_MELODY = static_cast<ProcName>(597);
// 0x008883BE
extern const ProcName PROC_BS_MENU_EDIT = static_cast<ProcName>(598);
// 0x008883C0
extern const ProcName PROC_BS_MENU_QR_READER = static_cast<ProcName>(599);
// 0x008883C2
extern const ProcName PROC_BS_MENU_CATALOG = static_cast<ProcName>(600);
// 0x008883C4
extern const ProcName PROC_BS_MENU_REACTION = static_cast<ProcName>(601);
// 0x008883C6
extern const ProcName PROC_BS_MENU_TOUR_SELECT = static_cast<ProcName>(602);
// 0x008883C8
extern const ProcName PROC_BS_MENU_AREA_SELECT = static_cast<ProcName>(603);
// 0x008883CA
extern const ProcName PROC_BS_MENU_AREA_RESULT = static_cast<ProcName>(604);
// 0x008883CC
extern const ProcName PROC_BS_MENU_QR_ENCODER = static_cast<ProcName>(605);
// 0x008883CE
extern const ProcName PROC_BS_MENU_MODEL_HOME_BOARD = static_cast<ProcName>(606);
// 0x008883D0
extern const ProcName PROC_BS_MENU_MY_DESIGN_DREAM_PRESENT = static_cast<ProcName>(607);
// 0x008883D2
extern const ProcName PROC_BS_MENU_BG = static_cast<ProcName>(608);
// 0x008883D4
extern const ProcName PROC_BS_MENU_ROOM_MGR = static_cast<ProcName>(609);
// 0x008883D6
extern const ProcName PROC_BS_MENU_NFC_READER = static_cast<ProcName>(610);
// 0x008883D8
extern const ProcName PROC_BS_COMMON_DIALOG = static_cast<ProcName>(611);
// 0x008883DA
extern const ProcName PROC_BS_MENU_CAMPER = static_cast<ProcName>(612);
// 0x008883DC
extern const ProcName PROC_BS_MENU_INTERIOR_EDITOR = static_cast<ProcName>(613);
// 0x008883DE
extern const ProcName PROC_BS_MENU_RANDOM_HEADS_UP = static_cast<ProcName>(614);
// 0x008883E0
extern const ProcName PROC_BS_MENU_TICKET_EXCHANGE = static_cast<ProcName>(615);
// 0x008883E2
extern const ProcName PROC_BS_MENU_AMIIBO_PHOTO = static_cast<ProcName>(616);
// 0x008883E4
extern const ProcName PROC_BS_MENU_APPRAISER = static_cast<ProcName>(617);
// 0x008883E6
extern const ProcName PROC_BS_SV_DEMO = static_cast<ProcName>(621);
// 0x008883E8
extern const ProcName PROC_BS_HAND_ITEM = static_cast<ProcName>(622);
// 0x008883EA
extern const ProcName PROC_BS_FG_PROC = static_cast<ProcName>(623);
// 0x008883EE
extern const ProcName PROC_BS_GR_RENDERER = static_cast<ProcName>(625);
// 0x008883F0
extern const ProcName PROC_BS_RETURN_SAVE_MGR = static_cast<ProcName>(626);
// 0x008883F2
extern const ProcName PROC_BS_DEMO_PROC = static_cast<ProcName>(627);
// 0x008883F4
extern const ProcName PROC_BS_DEMO_CANCEL_MGR = static_cast<ProcName>(628);
// 0x008883F6
extern const ProcName PROC_BS_INCLUDE_SAVE = static_cast<ProcName>(629);
// 0x008883F8
extern const ProcName PROC_BS_UPDATE_SELECT = static_cast<ProcName>(630);
// 0x008883FA
extern const ProcName PROC_BS_TAKUMI_FLOW_LOADER = static_cast<ProcName>(631);
// 0x008883FC
extern const ProcName PROC_BS_SEAD_PARTICLE_MGR = static_cast<ProcName>(632);
// 0x008883FE
extern const ProcName PROC_BS_SEAD_PARTICLE_DRAW_DEFAULT = static_cast<ProcName>(633);
// 0x00888400
extern const ProcName PROC_BS_SEAD_PARTICLE_DRAW_FOOTMARK = static_cast<ProcName>(634);
// 0x00888402
extern const ProcName PROC_BS_SEAD_PARTICLE_DRAW_FIREWORKS = static_cast<ProcName>(635);
// 0x00888404
extern const ProcName PROC_BS_SEAD_PARTICLE_DRAW_MINIGAME = static_cast<ProcName>(636);
// 0x00888406
extern const ProcName PROC_BS_SEAD_PARTICLE_DRAW_2D = static_cast<ProcName>(637);
// 0x00888408
extern const ProcName PROC_BS_MODEL_EFFECT_MGR = static_cast<ProcName>(638);
// 0x0088840A
extern const ProcName PROC_NAME_NUM = PROC_NAME_COUNT;
