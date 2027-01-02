#pragma once

#include "decomp.h"
#include "state/dBase.h"

namespace state {
// Instantiations found in the binary:
//   state::Mode<AddressSelectWindow>  typeinfo 0x008D3428
//   state::Mode<AtmWindow>  typeinfo 0x008D35F0
//   state::Mode<BlackToBtn>  typeinfo 0x008D314C
//   state::Mode<BlackWait>  typeinfo 0x008D35FC
//   state::Mode<BookIconBase>  typeinfo 0x008D31B8
//   state::Mode<BsCommonDialog>  typeinfo 0x008D326C
//   state::Mode<BsHandCursor>  typeinfo 0x008D31C4
//   state::Mode<BsMenuAtm>  typeinfo 0x008D3608
//   state::Mode<BsMenuBbsEditer>  typeinfo 0x008D32E4
//   state::Mode<BsMenuBbsMgr>  typeinfo 0x008D31D0
//   state::Mode<BsMenuBestFriendList>  typeinfo 0x008D3464
//   state::Mode<BsMenuBestFriendListMgr>  typeinfo 0x008D34F4
//   state::Mode<BsMenuBestFriendRegister>  typeinfo 0x008D350C
//   state::Mode<BsMenuBg>  typeinfo 0x008D35A8
//   state::Mode<BsMenuBingoCard>  typeinfo 0x008D32F0
//   state::Mode<BsMenuBook>  typeinfo 0x008D3158
//   state::Mode<BsMenuBorrowThingList>  typeinfo 0x008D34B8
//   state::Mode<BsMenuBulletinBoard>  typeinfo 0x008D3434
//   state::Mode<BsMenuCatalog>  typeinfo 0x008D320C
//   state::Mode<BsMenuChat>  typeinfo 0x008D3164
//   state::Mode<BsMenuChest>  typeinfo 0x008D31A0
//   state::Mode<BsMenuCoolbox>  typeinfo 0x008D3218
//   state::Mode<BsMenuEdit>  typeinfo 0x008D3170
//   state::Mode<BsMenuExplainPlate>  typeinfo 0x008D33D4
//   state::Mode<BsMenuFriendChatLog>  typeinfo 0x008D3440
//   state::Mode<BsMenuItem>  typeinfo 0x008D317C
//   state::Mode<BsMenuItemChange>  typeinfo 0x008D3338
//   state::Mode<BsMenuItemSelect>  typeinfo 0x008D3344
//   state::Mode<BsMenuLetter>  typeinfo 0x008D31DC
//   state::Mode<BsMenuLetterEditer>  typeinfo 0x008D33E0
//   state::Mode<BsMenuLetterMgr>  typeinfo 0x008D32FC
//   state::Mode<BsMenuLetterStock>  typeinfo 0x008D3398
//   state::Mode<BsMenuMailSelect>  typeinfo 0x008D3350
//   state::Mode<BsMenuMailbox>  typeinfo 0x008D3224
//   state::Mode<BsMenuMain>  typeinfo 0x008D3188
//   state::Mode<BsMenuMap>  typeinfo 0x008D3614
//   state::Mode<BsMenuMapVillage>  typeinfo 0x008D335C
//   state::Mode<BsMenuMelody>  typeinfo 0x008D31E8
//   state::Mode<BsMenuMgr>  typeinfo 0x008D3620
//   state::Mode<BsMenuMiiSelect>  typeinfo 0x008D3308
//   state::Mode<BsMenuModelHomeBoard>  typeinfo 0x008D3470
//   state::Mode<BsMenuMyDesign>  typeinfo 0x008D3278
//   state::Mode<BsMenuMyDesignDreamPresent>  typeinfo 0x008D3524
//   state::Mode<BsMenuMyDesignKeep>  typeinfo 0x008D33EC
//   state::Mode<BsMenuMyDesignSelect>  typeinfo 0x008D347C
//   state::Mode<BsMenuNumberInput>  typeinfo 0x008D33A4
//   state::Mode<BsMenuPassport>  typeinfo 0x008D3284
//   state::Mode<BsMenuPassportForFriend>  typeinfo 0x008D3500
//   state::Mode<BsMenuPassportForGhost>  typeinfo 0x008D34DC
//   state::Mode<BsMenuPassportForPhoto>  typeinfo 0x008D34E8
//   state::Mode<BsMenuRandomHeadsUp>  typeinfo 0x008D344C
//   state::Mode<BsMenuReaction>  typeinfo 0x008D3290
//   state::Mode<BsMenuRentalHaniwa>  typeinfo 0x008D33F8
//   state::Mode<BsMenuRoomLightSwitch>  typeinfo 0x008D34C4
//   state::Mode<BsMenuRoomMgr>  typeinfo 0x008D3230
//   state::Mode<BsMenuSantaBagSelect>  typeinfo 0x008D3488
//   state::Mode<BsMenuSendMailLand>  typeinfo 0x008D3404
//   state::Mode<BsMenuSendMailMe>  typeinfo 0x008D3368
//   state::Mode<BsMenuSetupTime>  typeinfo 0x008D3314
//   state::Mode<BsMenuSignList>  typeinfo 0x008D329C
//   ... 49 more
// a state machine that calls one member function of T per frame (names after libgarden). ARMCC emits GetName per T in
// the template area 0x82xxxx (instantiations in src/state/dMode.cpp); classes whose machine is a secondary base point
// their secondary vtable at it directly (it works on the Mode subobject).
template <typename T>
class Mode : public ::state::Base<T>
{
public:
    typedef typename ::state::Base<T>::Func Func;

    // a named state (debug)
    struct Info
    {
        const char* names;
        Func transition;
        Func state;

        bool IsState(const Func& func) const { return state == func; }
    };
    // the states of a machine
    struct Table
    {
        const Info* pInfos;  // 0x0
        u32 num;             // 0x4
    };

    Mode() : m_Callback(NULL), m_CallbackCounter(0), m_Calling(false)
    {
        m_Table.pInfos = NULL;
        m_Table.num = 0;
    }
    // (empty; ARMCC emitted copies for a few T, see src/state/dMode.cpp)
    virtual ~Mode() {}
    // the name of a state (debug; see FindName)
    virtual const char* GetName(Func func) const { return FindName(func); }

    // (inline) the name of a state from the table (the last match; none when disabled; name is ours). The classes with
    // a table override GetName with it (copies in the template area, e.g. 0x0082D7B8 for MsgWindow).
    const char* FindName(Func func) const
    {
        if (!this->m_Enabled) {
            return NULL;
        }
        const char* name = NULL;
        const Table& table = m_Table;
        const Info* info = table.pInfos;
        for (u32 i = 0; i < table.num; i++, info++) {
            if (info->state == func) {
                name = info->names;
            }
        }
        return name;
    }

    // the state becomes func if the table has it (its transition is called once; name is ours; copies per T in the
    // template area)
    void Change(Func func)
    {
        Func state = NULL;
        Func transition = NULL;
        const Table table = m_Table;
        const Info* info = table.pInfos;
        for (u32 i = 0; i < table.num; i++, info++) {
            if (info->IsState(func)) {
                if (info->transition != NULL) {
                    transition = info->transition;
                }
                state = func;
            }
        }
        if (state == NULL) {
            return;
        }
        m_Callback = state;
        if (transition != NULL) {
            m_Calling = true;
            (static_cast<T*>(this)->*transition)();
            m_Calling = false;
        }
    }
    // (inline) the table of the states; the machine starts in the first one after its transition (name is ours)
    void Start(const char* name, const Info* infos, u32 count)
    {
        this->m_pName = name;
        this->m_Enabled = false;
        m_Table.pInfos = infos;
        m_Table.num = count;
        m_Calling = false;
        if (infos[0].transition != NULL) {
            (static_cast<T*>(this)->*infos[0].transition)();
        }
        m_Callback = infos[0].state;
    }
    // calls the current state; counts the frames it stays the same
    void Call()
    {
        const Func func = m_Callback;
        CallIfSet(func);
        if (func == m_Callback) {
            m_CallbackCounter++;
        } else {
            m_CallbackCounter = 0;
        }
    }
    // (inline, names are ours) a function of the owner; CallIfSet does nothing for NULL
    void Invoke(const Func& func) { (static_cast<T*>(this)->*func)(); }
    void CallIfSet(Func func)
    {
        if (func != NULL) {
            Invoke(func);
        }
    }
    Func GetState() const { return m_Callback; }
    // (inline, name is ours) the state is func (the original passes the member function pointer, so a caller keeps
    // it as a constant in .constdata; a plain comparison with GetState() needs none)
    bool IsState(Func func) const { return m_Callback == func; }

    Func m_Callback;          // 0x0C
    u32 m_CallbackCounter;    // 0x14
    bool m_Calling;           // 0x18
    Table m_Table;            // 0x1C
};
} // namespace state
