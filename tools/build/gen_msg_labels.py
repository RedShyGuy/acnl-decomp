"""Generates the label enums of the message files that the game code uses by a fixed index or number.

usage: python tools/build/gen_msg_labels.py [file ...]

For every message file of FILES the script writes include/script/<header> with one enumerator per message:
- the files of Script/Str are used by index (0-based position in TXT2), the files of Script/Talk by number (the
  number of the label "NNN" of the LBL1 block, see TalkLabel/ITalkRecept::SetNumberText);
- the comment is the English text (romfs language 0);
- the names of an existing header are kept (rename an enumerator in the header, the script keeps the name); new names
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
        for value, text in entries:
            if value in known:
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
