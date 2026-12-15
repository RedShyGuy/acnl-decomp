#pragma once

#include "decomp.h"

namespace oml {
namespace framework {
class Process;
} // namespace framework
} // namespace oml

// the process classes of the game: the index into the tables of the ProcessManager (name after libgarden; the
// constants of the classes are variables of another file, see stage)
enum ProcName : u16
{
    PROC_NAME_BEGIN = 0,
    PROC_NAME_USED_COUNT = 0x27F,
    PROC_NAME_COUNT = 0x29D,
};

// the process classes (variables of another file; names after the process table of the binary)
extern const ProcName PROC_SC_STAGE;
extern const ProcName PROC_SC_STAGE_MINI_GAME_0;
extern const ProcName PROC_SC_STAGE_MINI_GAME_1;
extern const ProcName PROC_BS_ROOT;
extern const ProcName PROC_SC_BOOT;
extern const ProcName PROC_BS_MENU_MGR;
extern const ProcName PROC_BS_HAND_CURSOR;
extern const ProcName PROC_BS_MENU_MAIN;
extern const ProcName PROC_BS_NAME_WINDOW;
extern const ProcName PROC_BS_MENU_TAB;
extern const ProcName PROC_BS_MENU_MAP;
extern const ProcName PROC_BS_MENU_MAP_VILLAGE;
extern const ProcName PROC_BS_MENU_MAP_SELECT;
extern const ProcName PROC_BS_MENU_MAP_ISLAND;
extern const ProcName PROC_BS_MENU_MAP_LOBBY;
extern const ProcName PROC_BS_MENU_MAP_SHOPPING_STREET;
extern const ProcName PROC_BS_MENU_MAP_MODEL_HOME;
extern const ProcName PROC_BS_MENU_ITEM;
extern const ProcName PROC_BS_MENU_BOOK;
extern const ProcName PROC_BS_MENU_MY_DESIGN;
extern const ProcName PROC_BS_MENU_MY_DESIGN_SELECT;
extern const ProcName PROC_BS_MENU_MY_DESIGN_KEEP;
extern const ProcName PROC_BS_MENU_PASSPORT;
extern const ProcName PROC_BS_MENU_PASSPORT_FOR_FRIEND;
extern const ProcName PROC_BS_MENU_PASSPORT_FOR_GHOST;
extern const ProcName PROC_BS_MENU_PASSPORT_FOR_PHOTO;
extern const ProcName PROC_BS_MENU_ITEM_CHANGE;
extern const ProcName PROC_BS_MENU_ITEM_SELECT;
extern const ProcName PROC_BS_MENU_ITEM_MANNEQUIN;
extern const ProcName PROC_BS_MENU_SETUP_TIME;
extern const ProcName PROC_BS_MENU_ATM;
extern const ProcName PROC_BS_MENU_NUMBER_INPUT;
extern const ProcName PROC_BS_MENU_CHEST;
extern const ProcName PROC_BS_MENU_COOLBOX;
extern const ProcName PROC_BS_MENU_RENTAL_HANIWA;
extern const ProcName PROC_BS_MENU_SEND_MAIL_LAND;
extern const ProcName PROC_BS_MENU_SEND_MAIL_ME;
extern const ProcName PROC_BS_MENU_MAILBOX;
extern const ProcName PROC_BS_MENU_MAIL_SELECT;
extern const ProcName PROC_BS_MENU_LETTER_EDITER;
extern const ProcName PROC_BS_MENU_LETTER_STOCK;
extern const ProcName PROC_BS_MENU_LETTER_MGR;
extern const ProcName PROC_BS_MENU_BBS_EDITER;
extern const ProcName PROC_BS_MENU_BBS_MGR;
extern const ProcName PROC_BS_MENU_CHAT;
extern const ProcName PROC_BS_MENU_AUDIO_PLAYER_MGR;
extern const ProcName PROC_BS_MENU_AUDIO_PLAYER;
extern const ProcName PROC_BS_MENU_BEST_FRIEND_REGISTER;
extern const ProcName PROC_BS_MENU_SANTA_BAG_VIEW;
extern const ProcName PROC_BS_MENU_SANTA_BAG_SELECT;
extern const ProcName PROC_BS_MENU_BINGO_CARD;
extern const ProcName PROC_BS_MENU_EXPLAIN_PLATE;
extern const ProcName PROC_BS_MENU_INPUT_COMMENT;
extern const ProcName PROC_BS_MENU_BORROW_THING_LIST;
extern const ProcName PROC_BS_MENU_SIGN_LIST;
extern const ProcName PROC_BS_MENU_CREDIT;
extern const ProcName PROC_BS_MENU_WHAT_TREE_IS_THIS_TREE;
extern const ProcName PROC_BS_MENU_BEST_FRIEND_LIST_MGR;
extern const ProcName PROC_BS_MENU_BEST_FRIEND_LIST;
extern const ProcName PROC_BS_MENU_FRIEND_CHAT;
extern const ProcName PROC_BS_MENU_FRIEND_CHAT_LOG;
extern const ProcName PROC_BS_MENU_ROOM_LIGHT_SWITCH;
extern const ProcName PROC_BS_TRIP_LIST;
extern const ProcName PROC_BS_MENU_MII_SELECT;
extern const ProcName PROC_BS_MENU_MELODY;
extern const ProcName PROC_BS_MENU_EDIT;
extern const ProcName PROC_BS_MENU_QR_READER;
extern const ProcName PROC_BS_MENU_REACTION;
extern const ProcName PROC_BS_MENU_TOUR_SELECT;
extern const ProcName PROC_BS_MENU_AREA_SELECT;
extern const ProcName PROC_BS_MENU_AREA_RESULT;
extern const ProcName PROC_BS_MENU_QR_ENCODER;
extern const ProcName PROC_BS_MENU_MODEL_HOME_BOARD;
extern const ProcName PROC_BS_MENU_MY_DESIGN_DREAM_PRESENT;
extern const ProcName PROC_BS_MENU_BG;
extern const ProcName PROC_BS_MENU_ROOM_MGR;
extern const ProcName PROC_BS_MENU_NFC_READER;
extern const ProcName PROC_BS_MENU_CAMPER;
extern const ProcName PROC_BS_MENU_INTERIOR_EDITOR;
extern const ProcName PROC_BS_MENU_RANDOM_HEADS_UP;
extern const ProcName PROC_BS_MENU_TICKET_EXCHANGE;
extern const ProcName PROC_BS_MENU_APPRAISER;
extern const ProcName PROC_BS_DEMO_PROC;
extern const ProcName PROC_BS_MINI_GAME_0_BG;
extern const ProcName PROC_BS_MINI_GAME_0_MGR;
extern const ProcName PROC_BS_MINI_GAME_1_MGR;
extern const ProcName PROC_BS_AUDIO_LOAD_SIGNAL;
extern const ProcName PROC_BS_OUTDOOR_VIEW_MGR;
extern const ProcName PROC_BS_BUOY_MGR;
extern const ProcName PROC_BS_INDOOR_VIEW_MGR;
extern const ProcName PROC_BS_TOUR_FIELD_RES_MGR;
extern const ProcName PROC_BS_INDOOR_PLATE_MGR;
extern const ProcName PROC_BS_ART_PLATE_MGR;
extern const ProcName PROC_BS_FOSSIL_PLATE_MGR;
extern const ProcName PROC_BS_FORTUNE_VIEW_MGR;
extern const ProcName PROC_BS_CLUB_444_VIEW_MGR;
extern const ProcName PROC_BS_CHAR_ROOM_VIEW_MGR;
extern const ProcName PROC_BS_TOUR_MGR;
extern const ProcName PROC_BS_BG_SE_MGR;
extern const ProcName PROC_BS_EVENT_MGR;
extern const ProcName PROC_AC_PLAYER;
extern const ProcName PROC_BS_PLAYER_MGR;
extern const ProcName PROC_BS_INDOOR_DOOR_SE;
extern const ProcName PROC_BS_STRC_MGR;
extern const ProcName PROC_BS_MY_DESIGN_EDIT_MODEL;
extern const ProcName PROC_BS_STRC_CATALOG;
extern const ProcName PROC_BS_FLAG;
extern const ProcName PROC_BS_OBJ_CONTROL;
extern const ProcName PROC_AC_VERSATILE_PLATE;
extern const ProcName PROC_AC_VERSATILE_FLOW;
extern const ProcName PROC_AC_ROBJ_TRAIN;
extern const ProcName PROC_AC_ROBJ_COOLER_BOX;
extern const ProcName PROC_AC_BROCHURE_MSG;
extern const ProcName PROC_AC_ROBJ_PROJECTOR;
extern const ProcName PROC_AC_ROBJ_RAILWAY;
extern const ProcName PROC_AC_ROBJ_GATE;
extern const ProcName PROC_AC_ROBJ_SEWING_MACHINE;
extern const ProcName PROC_AC_ROBJ_SPEAKER;
extern const ProcName PROC_AC_ROBJ_POSTER;
extern const ProcName PROC_AC_ROBJ_CATALOG_MACHINE;
extern const ProcName PROC_AC_ROBJ_PERMA_MACHINE;
extern const ProcName PROC_AC_ROBJ_RESET_CHAIR;
extern const ProcName PROC_AC_ROBJ_RESET_TV;
extern const ProcName PROC_AC_ROBJ_RESET_MACHINE;
extern const ProcName PROC_AC_ROBJ_LIVE_CHAIR;
extern const ProcName PROC_AC_ROBJ_PLAYER_SELECT;
extern const ProcName PROC_BS_FTR_MGR;
extern const ProcName PROC_BS_TOUR_BALLOON_MGR;
extern const ProcName PROC_BS_VILLAGE_BALLOON_MGR;
extern const ProcName PROC_BS_FOG_MGR;
extern const ProcName PROC_BS_ESCAPE_FOG_MGR;
extern const ProcName PROC_BS_LIGHT_MGR;
extern const ProcName PROC_BS_LIGHT_AMBIENT;
extern const ProcName PROC_BS_LIGHT_AMBIENT_FIX;
extern const ProcName PROC_BS_LIGHT_AMBIENT_FIX_DEMO;
extern const ProcName PROC_BS_LIGHT_DIFFUSE_IN_OBJ;
extern const ProcName PROC_BS_LIGHT_DIFFUSE_IN_BG;
extern const ProcName PROC_BS_LIGHT_DIFFUSE_OUT_OBJ;
extern const ProcName PROC_BS_LIGHT_DIFFUSE_OUT_BG;
extern const ProcName PROC_BS_LIGHT_FIX_DEMO;
extern const ProcName PROC_BS_LIGHT_FIX_PARAM;
extern const ProcName PROC_BS_LIGHT_HEMI_SPHERE_FIX;
extern const ProcName PROC_BS_LIGHT_HEMI_SPHERE_FIX_DEMO;
extern const ProcName PROC_BS_LIGHT_HEMI_SPHERE_IN;
extern const ProcName PROC_BS_LIGHT_HEMI_SPHERE_OUT;
extern const ProcName PROC_BS_LIGHT_POINT_FIX;
extern const ProcName PROC_BS_LIGHT_DIFFUSE_CATALOG;
extern const ProcName PROC_BS_LIGHT_AMBIENT_CATALOG;
extern const ProcName PROC_BS_LIGHT_HEMI_SPHERE_CATALOG;
extern const ProcName PROC_BS_LIGHT_DIFFUSE_CLUB;
extern const ProcName PROC_BS_LIGHT_AMBIENT_CLUB;
extern const ProcName PROC_BS_LIGHT_HEMI_SPHERE_CLUB;
extern const ProcName PROC_BS_LIGHT_DIFFUSE_SHOWROOM;
extern const ProcName PROC_BS_LIGHT_HEMI_SPHERE_SHOWROOM;
extern const ProcName PROC_BS_LIGHT_DIFFUSE_DARKROOM;
extern const ProcName PROC_BS_LIGHT_HEMI_SPHERE_DARKROOM;
extern const ProcName PROC_BS_AMIIBO_CAMERA;
extern const ProcName PROC_BS_AMIIBO_PHOTO_MGR;
extern const ProcName PROC_BS_MENU_AMIIBO_SHUTTER;
extern const ProcName PROC_BS_VRBOX_SKY;
extern const ProcName PROC_BS_FIREWORK_MGR;
extern const ProcName PROC_BS_SHOOTING_STAR_MGR;
extern const ProcName PROC_BS_THUNDER_MGR;
extern const ProcName PROC_BS_WEATHER_RAIN;
extern const ProcName PROC_BS_WEATHER_SNOW;
extern const ProcName PROC_BS_WEATHER_SAKURA;
extern const ProcName PROC_BS_WEATHER_PAPER;
extern const ProcName PROC_BS_INSECT_FIELD_MGR;
extern const ProcName PROC_BS_INSECT_MUSEUM_MGR;
extern const ProcName PROC_BS_FISH_FIELD_MGR;
extern const ProcName PROC_BS_FISH_MUSEUM_MGR;
extern const ProcName PROC_BS_SEALIFE_MUSEUM_MGR;
extern const ProcName PROC_BS_SHOW_MGR;
extern const ProcName PROC_AC_OBJECT_SHOW;
extern const ProcName PROC_BS_COCKROACH_MGR;
extern const ProcName PROC_AC_COCKROACH;
extern const ProcName PROC_BS_PIKO_HAN_OBJ_MGR;
extern const ProcName PROC_AC_PIKO_HAN_OBJ;
extern const ProcName PROC_BS_NPC_MGR;
extern const ProcName PROC_AC_NPC_DEMO_DOLL_SP;
extern const ProcName PROC_AC_NPC_SP_ASAMI;
extern const ProcName PROC_AC_NPC_SP_DJKK;
extern const ProcName PROC_AC_NPC_SP_DREAM;
extern const ProcName PROC_AC_NPC_SP_EXHIBITION_IN;
extern const ProcName PROC_AC_NPC_SP_FORTUNETELLER;
extern const ProcName PROC_AC_NPC_SP_FUTA;
extern const ProcName PROC_AC_NPC_SP_HONMA;
extern const ProcName PROC_AC_NPC_SP_KAPPEIS_KID_ONE;
extern const ProcName PROC_AC_NPC_SP_RESETSAN;
extern const ProcName PROC_AC_NPC_SP_KAPPEI;
extern const ProcName PROC_AC_NPC_SP_KAMEYAMA_TENT;
extern const ProcName PROC_AC_NPC_SP_KOTOBUKI_ANNOUNCE;
extern const ProcName PROC_AC_NPC_SP_KOTOBUKI_HIDE_AND_SEEK;
extern const ProcName PROC_AC_NPC_SP_KOTOBUKI_FLOWER;
extern const ProcName PROC_AC_NPC_SP_KOTOBUKI_FISH;
extern const ProcName PROC_AC_NPC_SP_KOTOBUKI_INSECT;
extern const ProcName PROC_AC_NPC_SP_KOTOBUKI_BALLOON;
extern const ProcName PROC_AC_NPC_SP_KOTOBUKI_BORROWING_RACE;
extern const ProcName PROC_AC_NPC_SP_KOTOBUKI_DIVING;
extern const ProcName PROC_AC_NPC_SP_KOTOBUKI_FOSSIL_DIG;
extern const ProcName PROC_AC_NPC_SP_KOTOBUKI_MAZE;
extern const ProcName PROC_AC_NPC_SP_KOTOBUKI_MINING;
extern const ProcName PROC_AC_NPC_SP_KOTOBUKI_PIKO_HAN;
extern const ProcName PROC_AC_NPC_SP_KOTOBUKI_TREASURE_HUNT;
extern const ProcName PROC_AC_NPC_SP_MASTER;
extern const ProcName PROC_AC_NPC_SP_PL_SELECT;
extern const ProcName PROC_AC_NPC_SP_SECRETARY_IN;
extern const ProcName PROC_AC_NPC_SP_SISYO;
extern const ProcName PROC_AC_NPC_SP_STATION_MASTER;
extern const ProcName PROC_AC_NPC_SP_TOTAKEKE;
extern const ProcName PROC_AC_NPC_SP_TRAIN;
extern const ProcName PROC_AC_NPC_SP_PERIKO;
extern const ProcName PROC_AC_NPC_SP_PERIMI;
extern const ProcName PROC_AC_NPC_SP_UOMASA_TENT;
extern const ProcName PROC_AC_NPC_SP_SHOP_CATHERINE;
extern const ProcName PROC_AC_NPC_SP_SHOP_CAMP;
extern const ProcName PROC_AC_NPC_SP_SHOP_FUKO;
extern const ProcName PROC_AC_NPC_SP_SHOP_GRACE;
extern const ProcName PROC_AC_NPC_SP_SHOP_ISLAND;
extern const ProcName PROC_AC_NPC_SP_SHOP_KINUYO;
extern const ProcName PROC_AC_NPC_SP_SHOP_KATE;
extern const ProcName PROC_AC_NPC_SP_SHOP_GARDENING;
extern const ProcName PROC_AC_NPC_SP_SHOP_POLICE_A;
extern const ProcName PROC_AC_NPC_SP_SHOP_POLICE_B;
extern const ProcName PROC_AC_NPC_SP_SHOP_RECYCLE;
extern const ProcName PROC_AC_NPC_SP_SHOP_REMAKE;
extern const ProcName PROC_AC_NPC_SP_SHOP_SHOES;
extern const ProcName PROC_AC_NPC_SP_SHOP_TANUKICHI;
extern const ProcName PROC_AC_NPC_SP_SHOP_TUBUKICHI;
extern const ProcName PROC_AC_NPC_SP_SHOP_MAMEKICHI;
extern const ProcName PROC_AC_NPC_SP_SHOP_TUNEKICHI;
extern const ProcName PROC_AC_NPC_SP_TOUR_DESK;
extern const ProcName PROC_AC_NPC_SP_TAKUMI_REAL_ESTATE;
extern const ProcName PROC_AC_NPC_SP_MANUAL_IMPORT;
extern const ProcName PROC_AC_NPC_SP_SECRETARY_TAKUMI_IMPORT;
extern const ProcName PROC_AC_NPC_SP_SENIOR_TAKUMI_IMPORT;
extern const ProcName PROC_AC_NPC_SP_SECRETARY_UPDATE_TRAIN;
extern const ProcName PROC_AC_NPC_SP_EXCHANGE_MASTER;
extern const ProcName PROC_AC_NPC_SP_EXCHANGE_RESET;
extern const ProcName PROC_AC_NPC_AUTO_CAMP_OUT;
extern const ProcName PROC_BS_AUTO_CAMP_BIRD_MGR;
extern const ProcName PROC_BS_SNOW_BALL_MGR;
extern const ProcName PROC_AC_SNOW_BALL;
extern const ProcName PROC_BS_GENERAL_OBJ;
extern const ProcName PROC_BS_CAFE_CUP_IN;
extern const ProcName PROC_AC_PHOTO_MGR;
extern const ProcName PROC_BS_GROW_UP;
extern const ProcName PROC_BS_CFL;
extern const ProcName PROC_SCRIPT_BASE;
extern const ProcName PROC_FONT_BASE;
extern const ProcName PROC_PHOTO_BS_INVOKE;
extern const ProcName PROC_BS_CAMERA;
extern const ProcName PROC_BS_SHADOW_VIEW_MGR;
extern const ProcName PROC_BS_SHADOW_MAP_MGR;
extern const ProcName PROC_BS_OBJ_CHECK_MGR;
extern const ProcName PROC_BS_TITLE;
extern const ProcName PROC_BS_SV_MGR;
extern const ProcName PROC_BS_TIME_BEL_WINDOW;
extern const ProcName PROC_BS_MENU_LETTER;
extern const ProcName PROC_BS_MENU_BULLETIN_BOARD;
extern const ProcName PROC_BS_SKB;
extern const ProcName PROC_BS_BALLOON_CHAT;
extern const ProcName PROC_BS_TELOP;
extern const ProcName PROC_BS_MENU_CATALOG;
extern const ProcName PROC_BS_COMMON_DIALOG;
extern const ProcName PROC_BS_MENU_AMIIBO_PHOTO;
extern const ProcName PROC_BS_SV_DEMO;
extern const ProcName PROC_BS_HAND_ITEM;
extern const ProcName PROC_BS_FG_PROC;
extern const ProcName PROC_BS_GR_RENDERER;
extern const ProcName PROC_BS_RETURN_SAVE_MGR;
extern const ProcName PROC_BS_DEMO_CANCEL_MGR;
extern const ProcName PROC_BS_INCLUDE_SAVE;
extern const ProcName PROC_BS_UPDATE_SELECT;
extern const ProcName PROC_BS_TAKUMI_FLOW_LOADER;
extern const ProcName PROC_BS_SEAD_PARTICLE_MGR;
extern const ProcName PROC_BS_SEAD_PARTICLE_DRAW_DEFAULT;
extern const ProcName PROC_BS_SEAD_PARTICLE_DRAW_FOOTMARK;
extern const ProcName PROC_BS_SEAD_PARTICLE_DRAW_FIREWORKS;
extern const ProcName PROC_BS_SEAD_PARTICLE_DRAW_MINIGAME;
extern const ProcName PROC_BS_SEAD_PARTICLE_DRAW_2D;
extern const ProcName PROC_BS_MODEL_EFFECT_MGR;

// the kind of a process (names after libgarden)
enum ProcType : u8
{
    PROC_TYPE_BASE = 0,
    PROC_TYPE_SCENE = 1,
    PROC_TYPE_ACTOR = 2,
};

// the number of the process classes (a variable of the file of the constants)
extern const ProcName PROC_AC_NPC_SP_MAIKO;
extern const ProcName PROC_AC_NPC_IN;
extern const ProcName PROC_AC_NPC_OUT;
extern const ProcName PROC_AC_NPC_SP_CAFE_TALK;
extern const ProcName PROC_AC_NPC_SP_SECRETARY_CEREMONY;
extern const ProcName PROC_AC_NPC_SP_SECRETARY_EVENT;
extern const ProcName PROC_AC_NPC_SP_SECRETARY_GP_EVENT;
extern const ProcName PROC_AC_NPC_SP_SECRETARY_P_WORKS;
extern const ProcName PROC_AC_NPC_SP_RAKOSUKE;
extern const ProcName PROC_AC_NPC_PLAYER_GHOST;
extern const ProcName PROC_AC_NPC_SP_KABURIBA;
extern const ProcName PROC_AC_NPC_SP_GRACE_OUT;
extern const ProcName PROC_AC_NPC_SP_JONNY;
extern const ProcName PROC_AC_NPC_SP_ROLLAN;
extern const ProcName PROC_AC_NPC_SP_PERIO_NORMAL;
extern const ProcName PROC_AC_NPC_SP_JINGLE;
extern const ProcName PROC_AC_NPC_SP_FRANKRIN;
extern const ProcName PROC_AC_NPC_SP_PUMPKING;
extern const ProcName PROC_AC_NPC_SP_PYONTAROU;
extern const ProcName PROC_AC_NPC_SP_TUNEKICHI_EVENT;
extern const ProcName PROC_AC_NPC_SP_CLEANING;
extern const ProcName PROC_AC_NPC_SP_UOMASA;
extern const ProcName PROC_AC_NPC_SP_KAMEYAMA;
extern const ProcName PROC_AC_NPC_SP_BERLINA;
extern const ProcName PROC_AC_NPC_SP_SECRETARY_PLANT_TREE;
extern const ProcName PROC_AC_NPC_SP_PROLOGUE_TANUKICHI;
extern const ProcName PROC_AC_NPC_SP_SECRETARY_OUT;
extern const ProcName PROC_AC_NPC_SP_PERIO_TUTORIAL;
extern const ProcName PROC_AC_NPC_SP_SECRETARY_ANNIVERSARY;
extern const ProcName PROC_AC_NPC_SP_PERIO_SPECIAL;
extern const ProcName PROC_AC_NPC_SP_PERIO_WARNING;
extern const ProcName PROC_AC_NPC_SP_PRE_SISYO;
extern const ProcName PROC_AC_NPC_SP_MYSTERY_CAT;
extern const ProcName PROC_AC_NPC_SP_PUMPKING_PRE;
extern const ProcName PROC_AC_NPC_SP_CLEANING_VISIT;
extern const ProcName PROC_AC_NPC_SP_PALLONCINO;
extern const ProcName PROC_AC_NPC_SP_YUTAROU_VISIT;
extern const ProcName PROC_AC_NPC_DEMO_DOLL;
extern const ProcName PROC_AC_NPC_DT;
extern const ProcName PROC_AC_NPC_SP_RESETSAN_IN;
extern const ProcName PROC_AC_NPC_SP_RACKETSAN_IN;
extern const ProcName PROC_AC_OBJ_WALL_HANG_BACK;
extern const ProcName PROC_AC_OBJ_WALL_HANG_UNIT_CURSOR;
extern const ProcName PROC_AC_STRC_POST;
extern const ProcName PROC_AC_STRC_TRAIN;
extern const ProcName PROC_AC_STRC_BOAT;
extern const ProcName PROC_AC_HOME_TICKET_MACHINE;
extern const ProcName PROC_AC_STRC_DEMO_PIER;
extern const ProcName PROC_AC_STRC_DOWNTOWN_LAMP;
extern const ProcName PROC_AC_STRC_DOWNTOWN_ATT;
extern const ProcName PROC_AC_STRC_BBS_BIRD;
extern const ProcName PROC_NAME_NUM;

class ProcMgr
{
public:
    // a process of the class as a child of parent (NULL for a process class out of range or a stopped parent)
    static oml::framework::Process* Create(ProcName name, oml::framework::Process* parent, u32 arg, ProcType type); // 0x0052A32C (name after libgarden)
    // a process of the class without a parent
    static oml::framework::Process* Create(ProcName name, u32 arg, ProcType type); // 0x0052A3B4 (name after libgarden)

    // the class of the process that is being made (0xFFFF: none; name is ours)
    static ProcName s_CreatingName;
};
