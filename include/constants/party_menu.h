#ifndef GUARD_CONSTANTS_PARTY_MENU_H
#define GUARD_CONSTANTS_PARTY_MENU_H

#define AILMENT_NONE  0
#define AILMENT_PSN   1
#define AILMENT_PRZ   2
#define AILMENT_SLP   3
#define AILMENT_FRZ   4
#define AILMENT_BRN   5
#define AILMENT_PKRS  6
#define AILMENT_FNT   7

#define TUTOR_MOVE_ACID             0
#define TUTOR_MOVE_AGILITY          1
#define TUTOR_MOVE_AMNESIA          2
#define TUTOR_MOVE_ANCIENT_POWER    3
#define TUTOR_MOVE_BELLY_DRUM       4
#define TUTOR_MOVE_BIDE             5
#define TUTOR_MOVE_BITE             6
#define TUTOR_MOVE_BODY_SLAM        7
#define TUTOR_MOVE_BUBBLE_BEAM       8
#define TUTOR_MOVE_CONFUSE_RAY      9
#define TUTOR_MOVE_COUNTER          10
#define TUTOR_MOVE_CRUNCH           11
#define TUTOR_MOVE_DEFENSE_CURL     12
#define TUTOR_MOVE_DOUBLE_EDGE      13
#define TUTOR_MOVE_DOUBLE_KICK      14
#define TUTOR_MOVE_DRAGON_BREATH    15
#define TUTOR_MOVE_DRAGON_RAGE      16
#define TUTOR_MOVE_DREAM_EATER      17
#define TUTOR_MOVE_DYNAMIC_PUNCH    18
#define TUTOR_MOVE_ENDURE           19
#define TUTOR_MOVE_EXPLOSION        20
#define TUTOR_MOVE_FIRE_PUNCH       21
#define TUTOR_MOVE_FLAME_WHEEL      22
#define TUTOR_MOVE_FURY_CUTTER      23
#define TUTOR_MOVE_GUST             24
#define TUTOR_MOVE_HEADBUTT         25
#define TUTOR_MOVE_HEAT_WAVE        26
#define TUTOR_MOVE_HYPNOSIS         27
#define TUTOR_MOVE_ICE_PUNCH        28
#define TUTOR_MOVE_ICICLE_SPEAR     29
#define TUTOR_MOVE_ICY_WIND         30
#define TUTOR_MOVE_KNOCK_OFF        31
#define TUTOR_MOVE_LEECH_LIFE       32
#define TUTOR_MOVE_MAGNITUDE        33
#define TUTOR_MOVE_MEGA_DRAIN       34
#define TUTOR_MOVE_MEGA_KICK        35
#define TUTOR_MOVE_MEGA_PUNCH       36
#define TUTOR_MOVE_METRONOME        37
#define TUTOR_MOVE_MIMIC            38
#define TUTOR_MOVE_MIRROR_COAT      39
#define TUTOR_MOVE_MIRROR_MOVE      40
#define TUTOR_MOVE_MUD_SLAP         41
#define TUTOR_MOVE_NIGHTMARE        42
#define TUTOR_MOVE_PAY_DAY          43
#define TUTOR_MOVE_PIN_MISSILE      44
#define TUTOR_MOVE_POISON_FANG      45
#define TUTOR_MOVE_POISON_GAS       46
#define TUTOR_MOVE_PSYCH_UP         47
#define TUTOR_MOVE_PSYWAVE          48
#define TUTOR_MOVE_RAGE             49
#define TUTOR_MOVE_REVERSAL         50
#define TUTOR_MOVE_ROCK_BLAST       51
#define TUTOR_MOVE_ROCK_SLIDE       52
#define TUTOR_MOVE_ROLLOUT           53
#define TUTOR_MOVE_SEISMIC_TOSS     54
#define TUTOR_MOVE_SKULL_BASH       55
#define TUTOR_MOVE_SKY_ATTACK        56
#define TUTOR_MOVE_SLEEP_TALK       57
#define TUTOR_MOVE_SLUDGE            58
#define TUTOR_MOVE_SMOG              59
#define TUTOR_MOVE_SNORE             60
#define TUTOR_MOVE_SOFT_BOILED      61
#define TUTOR_MOVE_SPITE             62
#define TUTOR_MOVE_SUBMISSION       63
#define TUTOR_MOVE_SUBSTITUTE       64
#define TUTOR_MOVE_SWAGGER           65
#define TUTOR_MOVE_SWIFT             66
#define TUTOR_MOVE_SWEET_SCENT      67
#define TUTOR_MOVE_SWORDS_DANCE     68
#define TUTOR_MOVE_THUNDER_PUNCH    69
#define TUTOR_MOVE_THUNDER_WAVE     70
#define TUTOR_MOVE_TRI_ATTACK       71
#define TUTOR_MOVE_TWISTER           72
#define TUTOR_MOVE_VOLT_TACKLE      73
#define TUTOR_MOVE_WATER_GUN        74
#define TUTOR_MOVE_WHIRLPOOL        75
#define TUTOR_MOVE_ZAP_CANNON       76

#define TUTOR_MOVE_COUNT            77

#define TUTOR_MOVE_FRENZY_PLANT     77
#define TUTOR_MOVE_BLAST_BURN       78
#define TUTOR_MOVE_HYDRO_CANNON     79

#define FIELD_MOVE_FLASH        0
#define FIELD_MOVE_CUT          1
#define FIELD_MOVE_FLY          2
#define FIELD_MOVE_STRENGTH     3
#define FIELD_MOVE_SURF         4
#define FIELD_MOVE_ROCK_SMASH   5
#define FIELD_MOVE_WATERFALL    6
#define FIELD_MOVE_TELEPORT     7
#define FIELD_MOVE_DIG          8
#define FIELD_MOVE_MILK_DRINK   9
#define FIELD_MOVE_SOFT_BOILED  10
#define FIELD_MOVE_SWEET_SCENT  11
#define FIELD_MOVE_END          12

#define PARTY_LAYOUT_SINGLE          0
#define PARTY_LAYOUT_DOUBLE          1
#define PARTY_LAYOUT_MULTI           2
#define PARTY_LAYOUT_MULTI_SHOWCASE  3  // The layout during the screen that appears just before a multi battle
#define PARTY_LAYOUT_COUNT           4
#define KEEP_PARTY_LAYOUT            0xFF

#define PARTY_MENU_TYPE_FIELD                     0 
#define PARTY_MENU_TYPE_IN_BATTLE                 1 
#define PARTY_MENU_TYPE_CONTEST                   2 
#define PARTY_MENU_TYPE_CHOOSE_SINGLE_MON         3 
#define PARTY_MENU_TYPE_CHOOSE_MULTIPLE_MONS      4  // multi battles, eReader battles, and some battle facilities
#define PARTY_MENU_TYPE_MULTI_SHOWCASE            5
#define PARTY_MENU_TYPE_DAYCARE                   6 
#define PARTY_MENU_TYPE_MOVE_RELEARNER            7 
#define PARTY_MENU_TYPE_UNION_ROOM_REGISTER       8  // trading board
#define PARTY_MENU_TYPE_UNION_ROOM_TRADE          9  // trading board
#define PARTY_MENU_TYPE_SPIN_TRADE                10 // Unused beta for Gen IV's Spin Trade
#define PARTY_MENU_TYPE_MINIGAME                  11
#define PARTY_MENU_TYPE_EGG_MOVE_TUTOR            12

#define PARTY_ACTION_CHOOSE_MON         0
#define PARTY_ACTION_SEND_OUT           1
#define PARTY_ACTION_CANT_SWITCH        2
#define PARTY_ACTION_USE_ITEM           3
#define PARTY_ACTION_ABILITY_PREVENTS   4
#define PARTY_ACTION_GIVE_ITEM          5  
#define PARTY_ACTION_GIVE_PC_ITEM       6
#define PARTY_ACTION_GIVE_MAILBOX_MAIL  7
#define PARTY_ACTION_SWITCH             8
#define PARTY_ACTION_SWITCHING          9
#define PARTY_ACTION_SOFTBOILED         10
#define PARTY_ACTION_CHOOSE_AND_CLOSE   11
#define PARTY_ACTION_MOVE_TUTOR         12
#define PARTY_ACTION_MINIGAME           13
#define PARTY_ACTION_REUSABLE_ITEM      14

// IDs for DisplayPartyMenuStdMessage, to display the message at the bottom of the party menu
#define PARTY_MSG_CHOOSE_MON                0
#define PARTY_MSG_CHOOSE_MON_OR_CANCEL      1
#define PARTY_MSG_CHOOSE_MON_AND_CONFIRM    2
#define PARTY_MSG_MOVE_TO_WHERE             3 
#define PARTY_MSG_TEACH_WHICH_MON           4
#define PARTY_MSG_USE_ON_WHICH_MON          5
#define PARTY_MSG_GIVE_TO_WHICH_MON         6
#define PARTY_MSG_NOTHING_TO_CUT            7
#define PARTY_MSG_CANT_SURF_HERE            8
#define PARTY_MSG_ALREADY_SURFING           9
#define PARTY_MSG_CURRENT_TOO_FAST          10
#define PARTY_MSG_ENJOY_CYCLING             11
#define PARTY_MSG_ALREADY_IN_USE            12
#define PARTY_MSG_CANT_USE_HERE             13
#define PARTY_MSG_NO_MON_FOR_BATTLE         14
#define PARTY_MSG_CHOOSE_MON_2              15
#define PARTY_MSG_NOT_ENOUGH_HP             16
#define PARTY_MSG_THREE_MONS_ARE_NEEDED     17
#define PARTY_MSG_TWO_MONS_ARE_NEEDED       18
#define PARTY_MSG_MONS_CANT_BE_SAME         19
#define PARTY_MSG_NO_SAME_HOLD_ITEMS        20
#define PARTY_MSG_UNUSED                    21
#define PARTY_MSG_DO_WHAT_WITH_MON          22
#define PARTY_MSG_RESTORE_WHICH_MOVE        23
#define PARTY_MSG_BOOST_PP_WHICH_MOVE       24
#define PARTY_MSG_DO_WHAT_WITH_ITEM         25
#define PARTY_MSG_DO_WHAT_WITH_MAIL         26
#define PARTY_MSG_NONE                      127

// IDs for DisplayPartyPokemonDescriptionText, to display a message in the party pokemon's box
#define PARTYBOX_DESC_NO_USE      0
#define PARTYBOX_DESC_ABLE_3      1
#define PARTYBOX_DESC_FIRST       2
#define PARTYBOX_DESC_SECOND      3
#define PARTYBOX_DESC_THIRD       4
#define PARTYBOX_DESC_ABLE        5
#define PARTYBOX_DESC_NOT_ABLE    6
#define PARTYBOX_DESC_ABLE_2      7
#define PARTYBOX_DESC_NOT_ABLE_2  8
#define PARTYBOX_DESC_LEARNED     9

#define SELECTWINDOW_ACTIONS  0
#define SELECTWINDOW_ITEM     1
#define SELECTWINDOW_MAIL     2
#define SELECTWINDOW_MOVES    3

enum
{
    CHOOSE_MONS_FOR_CABLE_CLUB_BATTLE,
    CHOOSE_MONS_FOR_BATTLE_TOWER,
    CHOOSE_MONS_FOR_UNION_ROOM_BATTLE,
};

#endif // GUARD_CONSTANTS_PARTY_MENU_H
