"""Generates the label enums of the message files that the game code uses by a fixed index or number.

usage: python tools/build/gen_msg_labels.py [file ...]

For every message file of FILES the script writes include/script/<header> with one enumerator per message:
- the files of Script/Str are used by index (0-based position in TXT2), the files of Script/Talk by number (the
  number of the label "NNN" of the LBL1 block, see TalkLabel/ITalkRecept::SetNumberText);
- the comment is the English text (romfs language 0);
- the names of an existing header are kept (rename an enumerator in the header, the script keeps the name), also those of
  numbers without a message in the file (the code uses them); new names
  come from NAMES of the entry, all others are <PREFIX>_UNKNOWN_<value>.
"""
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
ROMFS = os.path.join(ROOT, 'orig', '0004000000086300', 'romfs', 'Script')
OUT_DIR = os.path.join(ROOT, 'include', 'script')

# (file, directory, by number, enum, prefix, header, description, names {value: name})
FILES = [
    ('SYS_2D_Dialog_Text', 'Str', False, 'Sys2DDialogTextLabel', 'SYS_2D_DIALOG_TEXT', 'dSys2DDialogTextLabel.h',
     'the texts of the common dialog (DialogTextRequest::index, CommonDialogArg labels with this file)', {1: 'IMAGE_SHARE_LAUNCH', 2: 'IMAGE_SHARE_INTRO', 3: 'COUPON_ORDER_CONFIRM', 4: 'COUPONS_NOT_ENOUGH', 5: 'COUPON_ORDER_LIMIT', 6: 'COUPON_ORDERED', 7: 'TPC', 8: 'CHAT_BUTTON', 9: 'CHAT_FRIENDS_ALWAYS_ON', 10: 'FURNITURE_VISITOR', 11: 'FURNITURE_GATE_OPEN', 12: 'EXHIBITS_VISITOR', 13: 'EXHIBITS_GATE_OPEN', 14: 'FURNITURE_ONLINE', 15: 'EXHIBITS_ONLINE', 17: 'BROWSER_SYSTEM_UPDATE', 18: 'BROWSER_RESTRICTED', 19: 'IMAGE_SHARE_RESTRICTED', 20: 'INTRO_FASHION_FORWARD', 21: 'STAMP_FASHION_FORWARD', 22: 'INTRO_SMALL_TALK', 23: 'STAMP_SMALL_TALK', 24: 'FIRST_COUPONS', 25: 'TPC_UPDATED', 26: 'INITIATIVES', 60: 'RETURN_FROM_ISLAND', 61: 'RETURN_FROM_ISLAND_WAIT'}),
    ('SYS_2D_Dialog_Button', 'Str', True, 'Sys2DDialogButtonLabel', 'SYS_2D_DIALOG_BUTTON', 'dSys2DDialogButtonLabel.h',
     'the buttons of the dialog texts (tag 19 of SYS_2D_Dialog_Text)', {1: 'OK', 2: 'NEXT'}),
    ('SYS_Error', 'Talk', True, 'SysErrorLabel', 'SYS_ERROR', 'dSysErrorLabel.h',
     'the warnings of the menus (BsSvMgr::s_ErrorFile)', {1: 'EXHIBITION_COMPANY', 2: 'WALLPAPER_TENT', 3: 'CARPET_TENT', 6: 'SPREAD_TENT', 7: 'HANG_TENT', 8: 'WALL_FLOOR_COMPANY', 10: 'CARPET_COMPANY', 11: 'WALLPAPER_COMPANY', 12: 'PLACE_COMPANY', 14: 'FURNITURE_FULL', 15: 'NO_ROOM', 16: 'NO_DESIGN_SPACE', 17: 'STATION_GATE', 18: 'COMMUNICATION', 19: 'DESIGN_POCKETS_FULL', 20: 'MII_MASK_POCKETS', 22: 'EXHIBITION_ITEM', 23: 'DESIGN_ISLAND', 26: 'MAIL_FULL', 27: 'LETTERS_FULL', 28: 'CANNOT_PLANT', 29: 'CANNOT_BURY', 30: 'POCKETS_FULL', 31: 'POCKETS_FULL_PRESENT', 32: 'POCKETS_FULL_BELLS', 35: 'CANNOT_ATTACH', 37: 'STOPWATCH_WEEDS', 38: 'WALLET_FULL', 39: 'STOPWATCH_HIDE_AND_SEEK_OTHER', 40: 'STOPWATCH_HIDE_AND_SEEK', 41: 'TEXT_FULL', 42: 'STOPWATCH_DREAM', 45: 'CANNOT_HANG', 46: 'NO_SPACE', 47: 'WALL_FULL', 49: 'CANNOT_VIEW', 50: 'LETTER_DREAM', 51: 'PATTERN_VISITOR', 52: 'DESIGN_HANG_TENT', 53: 'NO_HANG_SPACE'}),
    ('SYS_Save', 'Talk', True, 'SysSaveLabel', 'SYS_SAVE', 'dSysSaveLabel.h',
     'the messages of saving (BsSvMgr::s_MessageFile; also the details of the save requests)', {1: 'MENU_NO_CONTINUE', 3: 'MENU', 4: 'SAVING', 6: 'SAVE_FAILED', 8: 'READ_FAILED', 9: 'PREPARING_START', 15: 'REFORMATTING', 18: 'CANNOT_SAVE_DREAM', 20: 'CANNOT_END_SESSION_BOAT', 21: 'SESSION_MENU', 22: 'CONFIRMING', 27: 'CANNOT_SAVE_HERE', 28: 'CANNOT_SAVE_ISLAND', 29: 'CANNOT_END_SESSION_ISLAND', 34: 'DELETE_ALL_CONFIRM'}),
    ('NPC_Obj_Common', 'Talk', True, 'NpcObjCommonLabel', 'NPC_OBJ_COMMON', 'dNpcObjCommonLabel.h',
     'the texts of objects that explain themselves (plates, signs)', {29: 'DEPARTMENT_STORE_FLOOR_GUIDE', 141: 'MUSEUM_PLATE_DONOR', 142: 'MUSEUM_PLATE_ANONYMOUS'}),
    ('SYS_Door', 'Talk', True, 'SysDoorLabel', 'SYS_DOOR', 'dSysDoorLabel.h',
     'the texts of doors and signs of rooms (BsIndoorPlateMgr)', {99: 'MUSEUM_SECOND_FLOOR_SIGN', 138: 'LEIF_OUT', 139: 'GARDEN_CORNER_CLOSED_EVENT'}),
    ('STR_Common', 'Str', False, 'StrCommonLabel', 'STR_COMMON', 'dStrCommonLabel.h',
     'common words (seasons, times of day, shop names)', {11: 'SPRING', 12: 'SUMMER', 13: 'FALL', 14: 'WINTER', 20: 'AM', 21: 'PM', 40: 'ANONYMOUS'}),
    ('STR_Map_name', 'Str', False, 'StrMapNameLabel', 'STR_MAP_NAME', 'dStrMapNameLabel.h',
     'the names on the town map', {0: 'POLICE', 1: 'CAFE', 2: 'TOWN_HALL', 3: 'STATION', 4: 'RECYCLER', 5: 'DOCK', 6: 'PLAZA', 7: 'SAMPLE_ROOM_1', 8: 'FOSSIL_DISPLAY_1', 9: 'SAMPLE_ROOM_2', 10: 'FOSSIL_DISPLAY_2', 11: 'SAMPLE_ROOM_3', 12: 'FOSSIL_DISPLAY_3', 13: 'SAMPLE_ROOM_4', 14: 'FOSSIL_DISPLAY_4', 15: 'HOUSE', 32: 'MAIN_STREET', 33: 'CAMPSITE', 34: 'VACANT_HOUSE', 35: 'CAMPGROUND'}),
    ('SYS_2D_Mail', 'Str', False, 'Sys2DMailLabel', 'SYS_2D_MAIL', 'dSys2DMailLabel.h',
     'the texts of the letter windows', {0: 'TO'}),
    ('STR_Mydesign', 'Str', False, 'StrMydesignLabel', 'STR_MYDESIGN', 'dStrMydesignLabel.h',
     'the texts of the designs', {30: 'NEW_DESIGN'}),
    ('STR_Week', 'Str', False, 'StrWeekLabel', 'STR_WEEK', 'dStrWeekLabel.h',
     'the names of the weekdays', {7: 'MONDAY', 8: 'TUESDAY', 9: 'WEDNESDAY', 10: 'THURSDAY', 11: 'FRIDAY', 12: 'SATURDAY', 13: 'SUNDAY'}),
    ('SYS_Tree', 'Str', False, 'SysTreeLabel', 'SYS_TREE', 'dSysTreeLabel.h',
     'the texts of the credits (BsMenuWhatTreeIsThisTree)', {0: 'TOWN', 1: 'MAYOR', 2: 'MAYOR_NAME', 3: 'RESIDENTS', 4: 'PLAYER_NAME', 5: 'VILLAGER_NAME', 6: 'HISTORY_TITLE', 7: 'DATE', 8: 'MAYOR_TOOK_OFFICE', 9: 'PLAYER_MOVED_IN', 10: 'VILLAGER_MOVED_IN', 11: 'OPENED_TT_MART', 12: 'OPENED_SUPER_TT', 13: 'OPENED_TIY', 14: 'OPENED_TT_EMPORIUM', 15: 'OPENED_GARDEN_SHOP', 16: 'OPENED_DREAM_SUITE', 17: 'OPENED_KICKS', 18: 'OPENED_SHAMPOODLE', 19: 'OPENED_CLUB_LOL', 20: 'OPENED_MUSEUM_2F', 21: 'OPENED_FORTUNE_TELLER', 22: 'OPENED_ROOST', 23: 'OPENED_POLICE_STATION', 24: 'OPENED_RESET_CENTER', 25: 'PROJECT_COMPLETED', 26: 'VISITORS', 27: 'VISITOR_COUNT', 28: 'VISITOR_COUNT_MAX'}),
    ('NPC_Honma_Exhibition', 'Talk', True, 'NpcHonmaExhibitionLabel', 'NPC_HONMA_EXHIBITION', 'dNpcHonmaExhibitionLabel.h',
     'the talk of Lyle in the Happy Home Academy (AcNpcSpHonma::TalkRecept)', {61: 'GOLD_EXTERIOR_1', 62: 'GOLD_EXTERIOR_2', 63: 'GOLD_EXTERIOR_3', 65: 'GOLD_EXTERIOR_4', 67: 'GOLD_EXTERIOR_5', 91: 'POINTS_10000', 98: 'POINTS_20000', 92: 'POINTS_30000', 93: 'POINTS_50000', 94: 'POINTS_70000', 95: 'POINTS_90000', 96: 'POINTS_100000', 97: 'POINTS_150000', 101: 'POINTS_300000', 102: 'POINTS_500000', 103: 'POINTS_700000', 104: 'POINTS_900000', 106: 'POINTS_1100000'}),
    ('NPC_Honma_Commentary', 'Talk', True, 'NpcHonmaCommentaryLabel', 'NPC_HONMA_COMMENTARY', 'dNpcHonmaCommentaryLabel.h',
     'the comments of Lyle on the evaluation of the house (AcNpcSpHonma::TalkRecept)', {64: 'COLLECTION_INSTRUMENTS', 65: 'COLLECTION_ART', 66: 'COLLECTION_MODELS', 67: 'COLLECTION_PLANTS', 68: 'COLLECTION_DOLLS', 71: 'INTERIOR_THEME', 76: 'FULL_SET', 81: 'COLOR', 86: 'LUCKY_YELLOW_WEST', 87: 'LUCKY_RED_EAST', 88: 'LUCKY_GREEN_SOUTH', 91: 'SERIES_1', 92: 'SERIES_2', 93: 'SERIES_3', 96: 'ITEM_POINTS', 97: 'ITEM_HARD_TO_OBTAIN', 98: 'ITEM_COLLECTORS_PIECE', 99: 'ITEM_EMPTY_99', 100: 'ITEM_EMPTY_100', 106: 'BONUS_LUCKY_COLOR', 107: 'BONUS_BIRTHDAY', 108: 'BONUS_FRIENDSHIP', 109: 'BONUS_SEA_CREATURE', 110: 'BONUS_BUG', 111: 'BONUS_FEBRUARY', 112: 'BONUS_MARCH', 113: 'BONUS_APRIL', 114: 'BONUS_AUGUST', 115: 'BONUS_OCTOBER', 116: 'BONUS_NOVEMBER', 117: 'BONUS_DECEMBER', 118: 'BONUS_MAY', 119: 'BONUS_JUNE', 121: 'DEDUCTION_FLOOR_ROOM', 122: 'DEDUCTION_FLOOR', 123: 'DEDUCTION_WALL_ROOM', 124: 'DEDUCTION_WALL', 131: 'NECESSITIES', 132: 'NECESSITIES_BONUS', 133: 'NECESSITIES_BONUS_MORE', 136: 'ADVICE_SERIES', 137: 'ADVICE_SETS', 138: 'ADVICE_NECESSITIES', 139: 'ADVICE_FENG_SHUI', 140: 'ADVICE_COLOR', 141: 'ADVICE_HAPPY_ITEMS', 142: 'ADVICE_THEMES', 143: 'ADVICE_NEATNESS', 144: 'ADVICE_POINTS', 145: 'ADVICE_CATEGORIES'}),
    ('NPC_Honma_3P', 'Talk', True, 'NpcHonma3PLabel', 'NPC_HONMA_3P', 'dNpcHonma3PLabel.h',
     'the stories of Lyle and Tom Nook (AcNpcSpHonma::TalkRecept::s_StoryMessages)', {1: 'STORY_ABLE_SISTERS', 131: 'REMARK_ABLE_SISTERS', 11: 'STORY_LEIF', 132: 'REMARK_LEIF', 21: 'STORY_NOOKLINGS', 133: 'REMARK_NOOKLINGS', 31: 'STORY_GRACIE', 134: 'REMARK_GRACIE', 41: 'STORY_SHAMPOODLE', 135: 'REMARK_SHAMPOODLE', 51: 'STORY_CLUB_LOL', 136: 'REMARK_CLUB_LOL', 61: 'STORY_KK_SLIDER', 137: 'REMARK_KK_SLIDER', 71: 'STORY_PHYLLIS', 138: 'REMARK_PHYLLIS', 81: 'STORY_CELESTE', 139: 'REMARK_CELESTE', 91: 'STORY_RESET_CENTER', 140: 'REMARK_RESET_CENTER', 101: 'STORY_CHESS', 141: 'REMARK_CHESS', 111: 'STORY_DAUGHTERS', 142: 'REMARK_DAUGHTERS', 121: 'STORY_TREATS', 143: 'REMARK_SHOP'}),
    ('STR_Select_SPnpc', 'Str', False, 'StrSelectSpNpcLabel', 'STR_SELECT_SPNPC', 'dStrSelectSpNpcLabel.h',
     'the choices of the talks of the special characters', {30: 'NEVER_MIND', 31: 'CHOOSE_ANOTHER', 32: 'QUIT_CHALLENGE', 33: 'THEME_HARMONIOUS', 34: 'THEME_ANTIQUE', 35: 'THEME_RUSTIC', 36: 'THEME_TRENDY', 37: 'THEME_FAIRY_TALE', 38: 'THEME_TOY_SHOP', 39: 'THEME_SCI_FI', 40: 'THEME_QUIRKY'}),
    ('STR_SPNpc_honma_HRA', 'Str', False, 'StrSpNpcHonmaHraLabel', 'STR_SPNPC_HONMA_HRA', 'dStrSpNpcHonmaHraLabel.h',
     'the rooms of a house in the comments of Lyle (AcNpcSpHonma::TalkRecept::GetRoomWord)', {0: 'FIRST_FLOOR_MAIN_ROOM', 1: 'RIGHT_WING', 2: 'LEFT_WING', 3: 'BACK_ROOM', 4: 'SECOND_FLOOR_ROOM', 5: 'FIRST_FLOOR_ROOM'}),
    ('STR_SPNpc_name', 'Str', True, 'StrSpNpcNameLabel', 'STR_SPNPC_NAME', 'dStrSpNpcNameLabel.h',
     'the names of the special characters (NpcSpTalkRecept::m_Name, by the number: StrMgr::GetStringNumbered)',
     {25: 'LYLE', 26: 'KATIE', 33: 'SHRUNK', 60: 'QUESTION_MARKS', 61: 'LEILANI', 70: 'WISP'}),
    ('SYS_Get_Cookie', 'Talk', True, 'SysGetCookieLabel', 'SYS_GET_COOKIE', 'dSysGetCookieLabel.h',
     'the messages of the fortune cookies (AcPlayer::UpdateEatItem: the first page, then the text of the cookie)',
     {1: 'FORTUNE_COOKIE_0', 60: 'REDD_COOKIE_0', 80: 'PRIZE_SLIP_INSIDE', 81: 'FORTUNE_INSIDE'}),
    ('SYS_Get_Insect', 'Talk', True, 'SysGetInsectLabel', 'SYS_GET_INSECT', 'dSysGetInsectLabel.h',
     'the messages of a bug, feather or snowflake caught with the net (AcPlayer::UpdateNetCatch); the bugs are '
     'INSECT_0 + item index, the feathers FEATHER_0 + item index',
     {1: 'INSECT_0', 75: 'SNOWFLAKE', 76: 'NO_ROOM_LET_GO', 77: 'NO_ROOM_SWAP_OR_LET_GO', 79: 'ALL_BUGS_CAUGHT_1',
      80: 'ALL_BUGS_CAUGHT_2', 83: 'NO_ROOM_SWAP_OR_DROP', 84: 'NO_ROOM_FORGET', 85: 'NO_ROOM_SWAP_OR_FORGET',
      86: 'DREAM', 87: 'ENCYCLOPEDIA', 89: 'FEATHER_0', 105: 'TOUR_WORTH', 106: 'TOUR_CAUGHT',
      107: 'TOUR_NOT_TARGET'}),
    ('SYS_Get_Fish', 'Talk', True, 'SysGetFishLabel', 'SYS_GET_FISH', 'dSysGetFishLabel.h',
     'the messages of a fish or another item caught with the rod (AcPlayer::UpdateRodCaught); the fish are '
     'FISH_0 + item name - NAME_BITTERLING',
     {1: 'FISH_0', 80: 'FISH_EGG', 81: 'NO_ROOM_LET_GO', 82: 'NO_ROOM_SWAP_OR_LET_GO', 83: 'NO_ROOM_SWAP_OR_DROP',
      84: 'ALL_FISH_CAUGHT_1', 85: 'ALL_FISH_CAUGHT_2', 86: 'DREAM', 87: 'ENCYCLOPEDIA', 93: 'SEA_BASS_AGAIN',
      105: 'TOUR_WORTH', 106: 'TOUR_CAUGHT', 107: 'TOUR_NOT_TARGET'}),
    ('SYS_Get_Diving', 'Talk', True, 'SysGetDivingLabel', 'SYS_GET_DIVING', 'dSysGetDivingLabel.h',
     'the messages of a sea creature caught while diving (AcPlayer::UpdateDiveCatch); the sea creatures are '
     'DIVE_FISH_0 + item index',
     {1: 'DIVE_FISH_0', 80: 'DIVE_FISH_EGG', 81: 'NO_ROOM_LET_GO', 82: 'NO_ROOM_SWAP_OR_LET_GO',
      83: 'NO_ROOM_SWAP_OR_DROP', 84: 'ALL_CAUGHT_1', 85: 'ALL_CAUGHT_2', 86: 'DREAM', 87: 'ENCYCLOPEDIA',
      88: 'NO_ROOM_SWAP_OR_FORGET', 105: 'TOUR_WORTH', 106: 'TOUR_CAUGHT', 107: 'TOUR_NOT_TARGET'}),
    ('SYS_Player', 'Talk', True, 'SysPlayerLabel', 'SYS_PLAYER', 'dSysPlayerLabel.h',
     'the messages of the player (PlayerSimpleMessage::Request)',
     {13: 'ROCK_BROKE_SOMETHING_INSIDE', 35: 'EGG_WINNING_TICKET', 36: 'EGG_GRAND_PRIZE_TICKET', 37: 'EGG_CANDY',
      46: 'AXE_BROKE', 72: 'MEGAPHONE_WIRELESS', 77: 'MEGAPHONE_FEEDBACK', 78: 'MEGAPHONE_MAIN_STREET'}),
]


def load_blocks(path, lang=0):
    data = open(path, 'rb').read()
    offsets = []
    i = 0
    while True:
        o, s = struct.unpack_from('<II', data, i * 8)
        if o == 0 or o >= len(data) or i > 20:
            break
        offsets.append((o, s))
        i += 1
    o, s = offsets[lang]
    m = data[o:o + s]
    count = struct.unpack_from('<H', m, 0xE)[0]
    p = 0x20
    blocks = {}
    for _ in range(count):
        name = m[p:p + 4].decode()
        size = struct.unpack_from('<I', m, p + 4)[0]
        blocks[name] = m[p + 0x10:p + 0x10 + size]
        p = (p + 0x10 + size + 15) & ~15
    return blocks


def read_texts(blocks):
    t = blocks['TXT2']
    n = struct.unpack_from('<I', t, 0)[0]
    texts = []
    for k in range(n):
        start = struct.unpack_from('<I', t, 4 + 4 * k)[0]
        end = struct.unpack_from('<I', t, 4 + 4 * (k + 1))[0] if k + 1 < n else len(t)
        raw = t[start:end]
        out = ''
        j = 0
        while j + 1 < len(raw):
            c = struct.unpack_from('<H', raw, j)[0]
            if c == 0xE:
                size = struct.unpack_from('<H', raw, j + 6)[0]
                out += '<tag>'
                j += 8 + size
                continue
            if c == 0:
                break
            out += chr(c)
            j += 2
        texts.append(out)
    return texts


def read_labels(blocks):
    b = blocks['LBL1']
    n = struct.unpack_from('<I', b, 0)[0]
    labels = {}
    for i in range(n):
        count, offset = struct.unpack_from('<II', b, 4 + 8 * i)
        p = offset
        for _ in range(count):
            length = b[p]
            name = b[p + 1:p + 1 + length].decode('latin1')
            index = struct.unpack_from('<I', b, p + 1 + length)[0]
            labels[index] = name
            p += 1 + length + 4
    return labels


def short(text):
    text = text.replace('\n', ' ').replace('"', "'").strip()
    text = ''.join(c if 0x20 <= ord(c) < 0xE000 else '?' for c in text)
    if len(text) > 60:
        text = text[:57] + '...'
    return text


def main():
    only = set(sys.argv[1:])
    os.makedirs(OUT_DIR, exist_ok=True)
    for (name, directory, by_number, enum, prefix, header, description, names) in FILES:
        if only and name not in only:
            continue
        blocks = load_blocks(os.path.join(ROMFS, directory, name + '.umsbt'))
        texts = read_texts(blocks)
        if by_number:
            labels = read_labels(blocks)
            entries = sorted((int(labels[i]), texts[i]) for i in range(len(texts)))
        else:
            entries = list(enumerate(texts))
        path = os.path.join(OUT_DIR, header)
        known = {}
        for value, n in names.items():
            known[value] = n
        if os.path.exists(path):
            for line in open(path, encoding='utf-8'):
                m = re.match(r'\s+%s_([A-Z0-9_]+) = (\d+),' % prefix, line)
                if m and not m.group(1).startswith('UNKNOWN_') and m.group(1) != 'NUM':
                    known.setdefault(int(m.group(2)), m.group(1))
        assert len(set(known.values())) == len(known), name
        kind = 'number (the label "NNN")' if by_number else 'index'
        out = ['#pragma once', '', '#include "decomp.h"', '',
               '// The labels of the message file %s (romfs Script/%s/%s.umsbt, %d messages):' % (
                   name, directory, name, len(texts)),
               '// %s.' % description,
               '// The values are the %s of a message. Named after their use in the decompiled code (comment: the' % kind,
               '// English text), the others are %s_UNKNOWN_<value> until their user is found. All names are ours;' % prefix,
               '// generated by tools/build/gen_msg_labels.py (it keeps the names of this header).',
               'enum %s : u16' % enum, '{']
        # a name of the header without a message in the file (the code uses a number the file lacks) is kept
        present = set(value for value, text in entries)
        entries = sorted(entries + [(value, None) for value in known if value not in present])
        for value, text in entries:
            if text is None:
                out.append('    %s_%s = %d,  // (no message with this number in the file)' % (prefix, known[value], value))
            elif value in known:
                out.append('    %s_%s = %d,  // "%s"' % (prefix, known[value], value, short(text)))
            else:
                out.append('    %s_UNKNOWN_%d = %d,' % (prefix, value, value))
        if not by_number:
            out.append('')
            out.append('    %s_NUM = %d,' % (prefix, len(texts)))
        out.append('};')
        open(path, 'w', encoding='utf-8', newline='\n').write('\n'.join(out) + '\n')
        print(path)


if __name__ == '__main__':
    main()
