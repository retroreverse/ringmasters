/* INFRM.C: RingMasters, a boxing game for Worldgroup (INFRM.DLL, DOS and NT).
 * The comment above each function is its address in the NT DLL, without the image base. */
#include "gcomm.h"
#include "majorbbs.h"
#include "fsdbbs.h"
#include "gme.h"
#include "infrmmsg.h"
#include "infrm.h"

struct module infrm_module = {"", module_logon, module_input, module_status, 0, 0, module_hangup, module_midnight,
        module_delete_user, module_shutdown};
Command commands[COMMANDS] = {
/*                         credits ringside pause punch */
    {"/a",  cmd_action,    0, 1, 1},
    {"?",   cmd_help,      0, 1, 1},
    {"blo", cmd_block,     0, 0, 1},
    {"bre", cmd_break},
    {"cha", cmd_challenge, 1, 0, 1},
    {"cli", cmd_clinch},
    {"dod", cmd_dodge,     0, 0, 1},
    {"hel", cmd_help,      0, 1, 1},
    {"hoo", cmd_punch,     1, 0, 0, 2},
    {"jab", cmd_punch,     0, 0, 0, 0},
    {"kid", cmd_punch,     1, 0, 0, 5},
    {"lis", cmd_list,      0, 1, 1},
    {"low", cmd_punch,     1, 0, 0, 3},
    {"nam", cmd_name,      0, 0, 1},
    {"rab", cmd_punch,     1, 0, 0, 4},
    {"rec", cmd_record,    0, 1, 1},
    {"say", cmd_say,       0, 1, 1},
    {"sta", cmd_status,    0, 1, 1},
    {"top", cmd_top,       0, 1, 1},
    {"upp", cmd_punch,     0, 0, 0, 1},
    {"vul", cmd_punch,     1, 0, 0, 6}};
Punch punches[PUNCHES] = {
/*                                                   needs skill str agl  acc        dmg  str   agl            skill */
    {"jab",              "a jab",                 0,  0, 10,  0,   0, 0, 0,  2, 0,   0, 0,  0, 0, 0,  0,  0},
    {"uppercut",         "an uppercut",           0,  0, 10,  0, -10, 0, 0,  4, 0,   0, 0,  0, 0, 0,  0,  0},
    {"hook",             "a hook",                0,  0, 20,  0, -20, 0, 0,  8, 0,   0, 0,  0, 0, 0,  0,  0},
    {"LOW BLOW",         "a LOW BLOW",            0,  0,  0,  0,   0, 0, 0, 10, 0, -10, 0,  0, 0, 0,  0,  0},
    {"RABBIT PUNCH",     "a RABBIT PUNCH",        0,  0,  0, 70, -20, 0, 0, 10, 0,   0, 0, -5, 0, 0,  0,  0},
    {"KIDNEY PUNCH",     "a KIDNEY PUNCH",        0,  0, 70,  0, -30, 0, 0, 10, 0,   0, 0,  0, 0, 0,  0, -5},
    {"VULCAN NECK GRIP", "THE VULCAN NECK GRIP",  0, 90, 70,  0, -70, 0, 0, 60, 0,   0, 0,  0, 0, 0, 10,  0}};
Topic topics[TOPICS] = {
    {"1", HLPJAB},
    {"2", HLPUPP},
    {"3", HLPHOO},
    {"4", HLPBLOK},
    {"5", HLPDODG},
    {"6", HLPCLIN},
    {"7", HLPBRK},
    {"8", HLPSTAT},
    {"9", HLPNAME},
    {"10", HLPREC},
    {"11", HLPTOP},
    {"12", HLPCHAL},
    {"13", HLPSAY},
    {"14", HLPACT},
    {"15", HLPX},
    {"16", HLPLIST},
    {"17", BOXHGEN},
    {"18", HLPPUNCH},
    {"19", HLPABIL},
    {"20", HLPSKIL},
    {"21", HLPSCORE},
    {"22", HLPSTRA},
    {"23", HLPSTRA2},
    {"24", HLPSTRA3},
    {"25", HLPSTRA4},
    {"26", HLP25},
    {"jab", HLPJAB},
    {"hook", HLPHOO},
    {"uppercut", HLPUPP},
    {"feint", HLPFEIN},
    {"block", HLPBLOK},
    {"dodge", HLPDODG},
    {"clinch", HLPCLIN},
    {"break", HLPBRK},
    {"say", HLPSAY},
    {"record", HLPREC},
    {"challenge", HLPCHAL},
    {"list", HLPLIST},
    {"/a ", HLPACT},
    {"name", HLPNAME},
    {"stat", HLPSTAT},
    {"top", HLPTOP},
    {"exit", HLPX},
    {"general", BOXHGEN},
    {"ability", HLPABIL},
    {"skill", HLPSKIL},
    {"strategy", HLPSTRA},
    {"strategy2", HLPSTRA2},
    {"strategy3", HLPSTRA3},
    {"strategy4", HLPSTRA4},
    {"score", HLPSCORE},
    {"punching", HLPPUNCH},
    {"intensity", HLPINT},
    {"location", HLPLOC},
    {"low", HLP25},
    {"list", GYMLIST},
    {"increase", GYMINC},
    {"decrease", GYMDEC}};
/* \377 is the full screen editor's space inside a choice */
Division divisions[DIVISIONS] = {
    {"Street\377Fighter   ",    0, 10},
    {"FlyWeight        ",      50, 10},
    {"Bantam Weight    ",     100, 10},
    {"LightWeight      ",     150, 10},
    {"Welter\377Weight    ",  250, 10},
    {"MiddleWeight     ",     500, 30},
    {"Light\377HeavyWeight",  750, 10},
    {"Cruiser\377Weight   ", 1000, 10},
    {"HeavyWeight      ",    1500, 30}};
char editor_fields[] = "IDNUM NAME(MIN=2) WEIGHT(ALT=Street\377Fighter ALT=FlyWeight ALT=Bantam\377Weight "
        "ALT=LightWeight ALT=Welter\377Weight ALT=MiddleWeight ALT=Light\377HeavyWeight ALT=Cruiser\377Weight "
        "ALT=HeavyWeight MULTICHOICE) STRENGTH(MIN=1 MAX=999) FAVPUNCH(ALT=NONE ALT=JAB ALT=UPPERCUT ALT=HOOK "
        "MULTICHOICE) ATKRATE(MIN=1 MAX=100) AGILITY(MIN=1 MAX=999)FAVLOC(ALT=NONE ALT=BODY ALT=HEAD MULTICHOICE) "
        "ATKFREQ(MIN=1 MAX=3) WILLPOWER(MIN=1 MAX=999)FAVINT(ALT=LIGHT ALT=HARD ALT=HAYMAKER MULTICHOICE) "
        "BOXSKILL(MIN=1 MAX=999)FAVDEF(ALT=NONE ALT=BLOCKING ALT=DODGING MULTICHOICE) WORTH(MIN=1 MAX=9999)"
        "ENDURANCE(MIN=1 MAX=999)DONE(ALT=SAVE ALT=EDIT ALT=QUIT MULTICHOICE)";
char editor_format[] = "IDNUM=%d%cNAME=%s%cWEIGHT=%s%cSTRENGTH=%d%cFAVPUNCH=%s%cATKRATE=%d%cAGILITY=%d%cFAVLOC=%s%c"
        "ATKFREQ=%d%cWILLPOWER=%d%cFAVINT=%s%cBOXSKILL=%d%cFAVDEF=%s%cWORTH=%d%cENDURANCE=%d%c";
SHORT registered = 0;
SHORT demo_expired = 0;
SHORT ring_count;
SHORT unused_nonlive;                       /* NLVBOX */
SHORT ring_credits;
SHORT may_leave_round;
SHORT top_count;
SHORT challenge_interval;
SHORT lowest_stat;
SHORT start_strength;
SHORT start_agility;
SHORT start_willpower;
SHORT start_skill;
SHORT start_endurance;
SHORT start_points;
SHORT logon_ads;
SHORT logon_ad_interval;
SHORT computer_count;                       /* places for computer opponents, one per ring */
SHORT max_warnings;
SHORT minimum_points;
SHORT module_number;
HMCVFILE infrm_messages;
DFAFILE *boxer_db;
DFAFILE *computer_db;
Record listed;
Player *players;
Player *player;
Player *opponent;
Ring rings[MAX_RINGS + 1];                  /* from 1 */
SHORT punch;                                /* index in punches */
SHORT defend_chance;
SHORT hit_chance;
SHORT computer_number;                      /* Record.number of a computer opponent */
char *activation_code;

/* 115c */
void EXPORT init__infrm(void)
{
    int i;
    DemoRecord demo;
    stzcpy(infrm_module.descrp, gmdnam("INFRM.MDF"), MNMSIZ);
    module_number = register_module(&infrm_module);
    infrm_messages = opnmsg("infrm.mcv");
    boxer_db = dfaOpen("infrmusr.dat", sizeof(Record), NULL);
    computer_db = dfaOpen("infrmcgo.dat", sizeof(Record), NULL);
    ring_count = numopt(BOXRINGS, 0, MAX_RINGS);
    computer_count = ring_count;
    unused_nonlive = ynopt(NLVBOX);
    ring_credits = numopt(RINGCCR, 0, 32767);
    may_leave_round = ynopt(BOXCEXIT);
    top_count = numopt(BOXTOP, 0, 32767);
    challenge_interval = numopt(CHALINTV, 0, 32767);
    lowest_stat = numopt(BOXSFLR, 0, 32767);
    start_strength = numopt(BOXSTR, 0, 100);
    start_agility = numopt(BOXAGL, 0, 100);
    start_willpower = numopt(BOXWILL, 0, 100);
    start_skill = numopt(BOXSKIL, 0, 100);
    start_endurance = numopt(BOXEND, 0, 32767);
    start_points = numopt(BOXPTS, 0, 32767);
    max_warnings = numopt(BOXWARNS, 0, 32767);
    minimum_points = numopt(BOXMSCOR, 0, 32767);
    logon_ads = ynopt(ADVERTIZ);
    logon_ad_interval = numopt(ADVERFRQ, 1, 32767);
    players = (Player *)alcmem(i = (nterms + computer_count) * sizeof(Player));
    memset(players, 0, i);
    memset(rings, 0, sizeof(rings));
    for (i = 1; i < MAX_RINGS + 1; ++i) {
        strncpy(rings[i].name, stgopt(BOXR1NM - 1 + i), 29);
        rings[i].name[29] = 0;
    }
    setmbk(infrm_messages);
    dclvda(fsdroom(RMAN, editor_fields, 0));
    dclvda(fsdroom(RMNAN, editor_fields, 0));
    activation_code = stgopt(ACTVCODE);
    registered = check_activation("INFRM", activation_code);
    if (!registered) {
        stzcpy(demo.userid, "*INFRM PARAMETER RECORD*", 30);
        stzcpy(demo.module, "INFRM", 25);
        dfaSetBlk(genbb);
        if (dfaAcqEQ(&demo, &demo, 0)) {
            if (demo.days_used > MAX_DEMO_DAYS) {
                demo_expired = 1;
                send_expiration_notice();
            }
        }
        else {
            demo.days_used = 0;
            dfaInsertV(&demo, sizeof(DemoRecord));
        }
    }
    rtkick(5, ring_tick);
    rtkick(3, computer_tick);
    usrnum = -1;
    shocst(spr("RingMasters %s", VERSION), "");
}

/* 1501 */
GBOOL module_input(void)
{
    int number;
    setmbk(infrm_messages);
    dfaSetBlk(boxer_db);
    player = &players[usrnum];
    switch (usrptr->substt) {
    case AT_ENTRY:
        if (!(player->record_flags & LOADED)) {
            if (!dfaAcqEQ(&player->record, usaptr->userid, 0)) {
                memset(&player->record, 0, sizeof(Record));
                create_record();
                dfaInsert(&player->record);
            }
            player->record_flags |= LOADED;
        }
        if (usaptr->sex == 'M')
            player->flags &= ~FEMALE;
        else
            player->flags |= FEMALE;
        prfmsg(INTRO, VERSION);
        send_to_user(usrnum);
        show_menu();
        usrptr->substt = AT_MENU;
        break;
    case AT_MENU:
        if (margc == 0) {
            prfmsg(BOXSMNU);
            send_to_user(usrnum);
            break;
        }
        if (isdigit(margv[0][0]) && (number = atoi(margv[0])) > 0 && number <= ring_count) {
            player->ring = number;
            show_ring_menu();
            usrptr->substt = AT_RING_MENU;
            break;
        }
        switch (toupper(margv[0][0])) {
        case 'G':
            prfmsg(GYMINTRO);
            send_to_user(usrnum);
            show_stats();
            prfmsg(BOXSPTS, player->record.points);
            send_to_user(usrnum);
            btupmt(usrnum, ')');
            usrptr->substt = AT_GYM;
            break;
        case 'R':
            prfmsg(BOXIRULE);
            prfmsg(BOXHTOPS);
            prfmsg(BOXRPMT);
            send_to_user(usrnum);
            usrptr->substt = AT_RULES;
            break;
        case 'T':
            cmd_top();
            prfmsg(BOXSMNU);
            send_to_user(usrnum);
            break;
        case 'E':
            if (!(usrptr->flags & MASTER)) {
                prfmsg(BOXSMNU);
                send_to_user(usrnum);
                break;
            }
            prfmsg(usrptr->substt = BOXEDIT);
            send_to_user(usrnum);
            break;
        case '?':
            show_menu();
            break;
        case 'X':
            prfmsg(BOXEXIT);
            send_to_user(usrnum);
            btupmt(usrnum, 0);
            return 0;
        default:
            show_menu();
        }
        break;
    case AT_RULES:
        rules_input();
        break;
    case AT_GYM:
        gym_input();
        break;
    case AT_RING_MENU:
        ring_menu_input();
        break;
    case AT_RINGSIDE:
        if (usrptr->pfnacc > 12) {
            byenow(BOXPFN2);
            return 1;
        }
        if (pfnlvl >= 2) {
            prfmsg(BOXPFN1);
            send_to_user(usrnum);
            return 1;
        }
        if (sameas(input, "x")) {
            usrptr->substt = AT_RING_MENU;
            prfmsg(BOXCHSRS);
            send_to_user(usrnum);
            btupmt(usrnum, 0);
            break;
        }
        if (margc > 0)
            run_command();
        else
            show_ring();
        break;
    case AT_FIGHT:
        find_opponent();
        set_opponent(usrnum);
        if (usrptr->pfnacc > 12) {
            module_hangup();
            byenow(BOXPFN2);
            clear_ring(player->ring);
            return 1;
        }
        if (pfnlvl >= 2) {
            prfmsg(BOXPFN1);
            send_to_user(usrnum);
            return 1;
        }
        if (sameas(input, "x")) {
            if ((rings[player->ring].flags & FIGHTING) && !may_leave_round) {
                prfmsg(CANTEXT);
                send_to_user(usrnum);
                prfmsg(BOXRUN, player->name);
                send_to_others(player->ring, usrnum);
            }
            else {
                usrptr->crdrat = mmucrr;
                prfmsg(BOXCHSRS);
                send_to_user(usrnum);
                prfmsg(CHICKEN, player->name);
                send_to_others(player->ring, usrnum);
                if (opponent != NULL && rings[player->ring].round > 0)
                    finish_match(opponent, player, BY_LEAVING, player->ring, othusn, usrnum);
                if (othusn >= nterms) {
                    outprf(usrnum);
                    players[othusn].ring = 0;
                    players[othusn].flags &= ~IN_RING;
                    players[othusn].flags &= ~COMPUTER_MATCH;
                }
                usrptr->substt = AT_RING_MENU;
                player->flags &= ~COMPUTER_MATCH;
                player->flags &= ~IN_RING;
                btupmt(usrnum, 0);
            }
        }
        else if (margc > 0)
            run_command();
        else
            show_ring();
        break;
    case BOXEDIT:
        editor_input();
        break;
    case BOXDELID:
        delete_input();
        break;
    case BOXMODID:
        modify_input();
        break;
    default:
        cncall();
        prf("");
        usrptr->substt = AT_MENU;
        prfmsg(BOXSMNU);
        outprf(usrnum);
    }
    clrprf();
    return 1;
}

/* 1c2b */
void ring_menu_input(void)
{
    if (margc == 0) {
        prfmsg(BOXCHSRS);
        send_to_user(usrnum);
        return;
    }
    if (sameas(input, "X")) {
        usrptr->substt = AT_MENU;
        prfmsg(BOXSMNU);
        send_to_user(usrnum);
        return;
    }
    if (sameas(input, "?")) {
        show_ring_menu();
        return;
    }
    if (sameas(input, "S")) {
        if (!hasmkey(BOXKEY)) {
            prfmsg(BOXLIVE);
            send_to_user(usrnum);
            prfmsg(BOXCHSRS);
            send_to_user(usrnum);
        }
        else if (count_boxers(player->ring) >= 2) {
            prfmsg(RINGFULL, player->ring);
            send_to_user(usrnum);
            prfmsg(BOXCHSRS);
            send_to_user(usrnum);
        }
        else if (!registered && demo_expired) {
            prfmsg(NOTREG);
            prfmsg(BOXCHSRS);
            send_to_user(usrnum);
        }
        else {
            reset_player(usrnum);
            usrptr->crdrat = ring_credits;
            enter_ring(player->ring);
        }
        return;
    }
    if (sameas(input, "R")) {
        reset_player(usrnum);
        prfmsg(RSINTRO1);
        show_ring();
        usrptr->substt = AT_RINGSIDE;
        btupmt(usrnum, ')');
        prfmsg(RSENTER, player->record.userid);
        send_to_others(player->ring, usrnum);
        send_to_user(usrnum);
        return;
    }
    prfmsg(BOXCHSRS);
    send_to_user(usrnum);
}

/* 1e57 */
void show_menu(void)
{
    int i;
    prfmsg(BOXMENUT);
    for (i = 1; i <= ring_count; ++i)
        prfmsg(BOXMENUM, i, rings[i].name);
    prfmsg((usrptr->flags & MASTER) ? BOXMENUS : BOXMENUB);
    send_to_user(usrnum);
}

/* 1eb3 */
void show_ring_menu(void)
{
    int i;
    int first = -1;
    int second = -1;
    for (i = 0; i < nterms + computer_count; ++i) {
        if (in_ring(i, player->ring)) {
            if (first == -1)
                first = i;
            else if (second == -1)
                second = i;
        }
    }
    prfmsg(BOXCHSRL, rings[player->ring].name, first == -1 ? " " : players[first].record.userid,
            second == -1 ? " " : players[second].record.userid);
    send_to_user(usrnum);
}

/* 1f64: the first three characters decide */
Command *find_command(char *text, Command *table, SHORT count)
{
    int order;
    Command *low;
    Command *middle;
    Command *high;
    low = table;
    high = table + (count - 1);
    while (low <= high) {
        middle = low + (high - low) / 2;
        if ((order = strncmp(text, middle->name, 3)) < 0) {
            if (middle == low)
                break;
            high = middle - 1;
        }
        else if (order > 0) {
            if (middle == high)
                break;
            low = middle + 1;
        }
        else
            return middle;
    }
    return 0;
}

/* 1fd8 */
void run_command(void)
{
    Command *command;
    char *text;
    if (margc == 0) {
        prfmsg(BOX4HELP);
        send_to_user(usrnum);
        return;
    }
    for (text = margv[0]; *text != '\0'; ++text)
        *text = tolower(*text);
    if ((command = find_command(margv[0], commands, COMMANDS)) != NULL) {
        if (!hasmkey(LIMITKEY) && command->needs_credits) {
            prfmsg(BOXRCRED);
            send_to_user(usrnum);
            return;
        }
        if (at_ringside(usrnum, player->ring) && !command->at_ringside) {
            prfmsg(RSCANTDO);
            send_to_user(usrnum);
            return;
        }
        if (in_ring(usrnum, player->ring) && !(rings[player->ring].flags & FIGHTING) && !command->between_rounds) {
            if (++players[usrnum].warnings < max_warnings) {
                prfmsg(REFWRN1);
                send_to_user(usrnum);
                prfmsg(REFWRN2, players[usrnum].name);
                send_to_others(player->ring, usrnum);
                return;
            }
            prfmsg(REFOUT1);
            send_to_user(usrnum);
            prfmsg(REFOUT2, players[usrnum].name);
            send_to_others(player->ring, usrnum);
            clear_ring(player->ring);
            return;
        }
        punch = command->punch;
        command->run();
        return;
    }
    prfmsg(BOX4HELP);
    send_to_user(usrnum);
}

/* 2203 */
void show_ring(void)
{
    int i;
    int total;
    int shown;
    if (in_ring(usrnum, player->ring)) {
        if (opponent == NULL)
            prfmsg(BOXJUSTU);
        else
            prfmsg(ISHERE, opponent->name);
    }
    else if ((total = count_boxers(player->ring)) <= 0)
        prfmsg(RS0INRNG);
    else {
        for (i = 0, shown = 0; i < nterms + computer_count; ++i) {
            if (in_ring(i, player->ring)) {
                ++shown;
                if (shown == total)
                    break;
                if (shown == 1)
                    prf("%s", players[i].name);
                else
                    prf(", %s", players[i].name);
            }
        }
        if (shown == 1)
            prfmsg(RS1INRNG, players[i].name);
        else if (rings[player->ring].flags & FIGHTING)
            prfmsg(RS2INRNG, players[i].name);
        else
            prfmsg(RS2INCOR, players[i].name);
    }
    for (i = 0, total = 0; i < nterms; ++i)
        if (at_ringside(i, player->ring))
            ++total;
    for (i = 0, shown = 0; i < nterms; ++i) {
        if (at_ringside(i, player->ring)) {
            ++shown;
            if (shown == total)
                break;
            if (shown == 1)
                prf("%s", players[i].record.userid);
            else
                prf(", %s", players[i].record.userid);
        }
    }
    if (shown == 1)
        prfmsg(RSWATCH1, players[i].record.userid);
    else if (shown >= 2)
        prfmsg(RSWATCH2, players[i].record.userid);
    prfmsg(RSROUND, rings[player->ring].round);
    prfmsg(BOX4HELP);
    send_to_user(usrnum);
}

/* 2484 */
void cmd_help(void)
{
    int i;
    if (margc != 2) {
        prfmsg(BOXHTOPS);
        prfmsg(BOXHTOPP);
    }
    else {
        for (i = 0; i < TOPICS; ++i) {
            if (sameto(margv[1], topics[i].name)) {
                prfmsg(topics[i].message);
                break;
            }
        }
        if (i >= TOPICS)
            prfmsg(BOXHTOPS);
    }
    send_to_user(usrnum);
}

/* 24fe */
void rules_input(void)
{
    int i;
    char *text;
    if (margc == 0)
        prfmsg(BOXRPMT);
    else if (sameas(input, "?")) {
        prfmsg(BOXHTOPS);
        prfmsg(BOXRPMT);
    }
    else if (sameas(input, "X")) {
        usrptr->substt = AT_MENU;
        prfmsg(BOXSMNU);
    }
    else {
        if (margc == 1)
            text = margv[0];
        else
            text = margv[1];
        for (i = 0; i < TOPICS; ++i) {
            if (sameto(text, topics[i].name)) {
                prfmsg(topics[i].message);
                break;
            }
        }
        prfmsg(BOXRPMT);
    }
    outprf(usrnum);
}

/* 25e1 */
void cmd_top(void)
{
    int i;
    if (player->record_flags & CHANGED) {
        if (dfaQueryEQ(usaptr->userid, 0)) {
            dfaAbsRec(NULL, 0);
            dfaUpdate(&player->record);
        }
        if (usroff(usrnum)->substt != AT_FIGHT)
            player->record_flags &= ~CHANGED;
    }
    prfmsg(BOXRANKH);
    for (i = DIVISIONS - 1; i > -1; --i) {
        prfmsg(BOXRANKT, divisions[i].name);
        if (i == DIVISIONS - 1)
            show_division(top_count, 0, divisions[i].score, 1);
        else if (i == 0)
            show_division(top_count, divisions[i + 1].score - 1, 0, 0);
        else
            show_division(top_count, divisions[i + 1].score - 1, divisions[i].score, 0);
    }
}

/* 26dc */
void show_division(SHORT count, LONG high, LONG low, SHORT heaviest)
{
    int shown = 0;
    SHORT found;
    LONG *key = &high;
    if (low == 0)
        low = 1;
    found = heaviest ? dfaQueryHI(1) : dfaQueryLE(key, 1);
    if (found)
        dfaAbsRec(&listed, 1);
    while (found && shown < count && listed.score >= low) {
        prfmsg(BOXRANKD, listed.name, listed.userid, listed.wins, listed.losses, listed.knockouts, l2as(listed.score));
        ++shown;
        found = dfaQueryPR();
        if (found)
            dfaAbsRec(&listed, 1);
    }
    if (shown == 0)
        prfmsg(BOXRANK0);
    send_to_user(usrnum);
}

/* 27c0 */
void cmd_record(void)
{
    int i;
    if (!count_boxers(player->ring))
        prfmsg(RS0INRNG);
    for (i = 0; i < nterms; ++i) {
        if (in_ring(i, player->ring)) {
            prfmsg(BOXREC2, players[i].name, players[i].record.userid,
                    divisions[division_of(players[i].record.score)].name);
            prfmsg(BOXREC3, l2as(players[i].record.score), players[i].record.wins, players[i].record.losses,
                    players[i].record.knockouts, players[i].record.tkos);
        }
    }
    send_to_user(usrnum);
}

/* 28c6 */
void cmd_say(void)
{
    if (margc > 1) {
        rstrin();
        if (at_ringside(usrnum, player->ring))
            prfmsg(BOXSNT3, player->name, margv[1]);
        else
            prfmsg(BOXSNT1, player->name, margv[1]);
        send_to_others(player->ring, usrnum);
        if (at_ringside(usrnum, player->ring))
            prfmsg(BOXSNT4);
        else
            prfmsg(BOXSNT2);
    }
    else
        prfmsg(HLPSAY);
    send_to_user(usrnum);
}

/* 299f */
void cmd_action(void)
{
    if (margc > 1) {
        rstrin();
        prfmsg(BOXACTN, player->name, margv[1]);
        send_to_all(player->ring);
    }
    else
        prfmsg(HLPACT);
}

/* 29e7 */
void cmd_name(void)
{
    if (margc >= 2) {
        rstrin();
        strncpy(player->name, margv[1], 29);
        player->name[29] = 0;
        strncpy(player->record.name, margv[1], 29);
        player->record.name[29] = 0;
        prfmsg(NAME1, player->name);
        player->record_flags |= CHANGED;
    }
    else
        prfmsg(NAME2);
    send_to_user(usrnum);
}

/* 2a81 */
void cmd_challenge(void)
{
    int found;
    int channel;
    int ring;
    if (margc >= 2) {
        if (isdigit(margv[1][0])) {
            if (players[usrnum].flags & COMPUTER_MATCH) {
                prf("You're already in a match.\r");
                send_to_user(usrnum);
                return;
            }
            ring = players[usrnum].ring;
            channel = nterms + ring - 1;
            dfaSetBlk(computer_db);
            computer_number = atoi(margv[1]);
            if (dfaAcqEQ(&players[channel].record, &computer_number, 1)) {
                reset_player(channel);
                players[channel].flags |= IN_RING;
                players[channel].flags |= COMPUTER_MATCH;
                players[channel].ring = ring;
                players[usrnum].flags |= COMPUTER_MATCH;
                enter_ring(ring);
                return;
            }
            prfmsg(BOXERNTF, computer_number);
        }
        else {
            rstrin();
            if ((found = find_user(margv[1])) == 1) {
                if (players[othusn].challenge_ticks)
                    prfmsg(BOXCHAL5, othuap->userid, (challenge_interval + 30) / 60);
                else {
                    prfmsg(BOXCHAL1, usaptr->userid);
                    if (injoth()) {
                        players[othusn].challenge_ticks = (challenge_interval + 7) / 5;
                        prfmsg(BOXCHAL2, othuap->userid);
                    }
                    else
                        prfmsg(BOXCHAL3, othuap->userid);
                }
            }
            else if (found == 0)
                prfmsg(BOXCHAL4, margv[1]);
            else
                prfmsg(AMBIGUS);
        }
    }
    else
        prfmsg(HLPCHAL);
    send_to_user(usrnum);
}

/* 2cb4: returns how many users the text can mean; if it is one, that is othusn */
SHORT find_user(char *name)
{
    int found = 0;
    int last;
    for (othusn = 0; othusn < nterms; ++othusn) {
        othusp = usroff(othusn);
        othuap = uacoff(othusn);
        if (othusp->usrcls >= SUPLON && othusn != usrnum && sameto(name, othuap->userid)) {
            last = othusn;
            ++found;
            if (sameas(name, othuap->userid))
                break;
        }
    }
    if (found == 1) {
        othusn = last;
        othusp = usroff(othusn);
        othuap = uacoff(othusn);
    }
    return found;
}

/* 2d8d */
void cmd_list(void)
{
    dfaSetBlk(computer_db);
    prfmsg(BOXLISTH);
    if (dfaQueryHI(0)) {
        do {
            dfaAbsRec(&listed, 0);
            prfmsg(BOXLISTD, listed.number, divisions[division_of(listed.score)].name, listed.name);
        } while (dfaQueryPR());
    }
    send_to_user(usrnum);
}

/* 2e1e */
void cmd_dodge(void)
{
    if (players[usrnum].strength <= 0) {
        prfmsg(BOXNDGD2, players[usrnum].name);
        send_to_all(players[usrnum].ring);
        return;
    }
    player->defense = DODGING;
    prfmsg(BOXREP02, "Dodging");
    send_to_user(usrnum);
}

/* 2e99 */
void cmd_block(void)
{
    player->defense = BLOCKING;
    prfmsg(BOXREP02, "blocking");
    send_to_user(usrnum);
}

/* 2ec4 */
void cmd_clinch(void)
{
    if (opponent == NULL) {
        prfmsg(NOONE);
        send_to_user(usrnum);
        return;
    }
    if ((opponent->flags & DOWN) || (player->flags & DOWN)) {
        prfmsg(CANTNOW);
        send_to_user(usrnum);
        return;
    }
    if (player->flags & CLINCHED) {
        prfmsg(BOXCLALR);
        send_to_user(usrnum);
        return;
    }
    if ((rand() % 101 <= player->agility && rand() % 101 > opponent->agility) || rand() % 101 < 10) {
        player->flags |= CLINCHED;
        opponent->flags |= CLINCHED;
        player->strength += 2;
        opponent->strength += 2;
        rings[player->ring].clinch_ticks = CLINCH_TICKS;
        prfmsg(BOXCL4, opponent->name);
        send_to_user(usrnum);
        prfmsg(BOXCL5, player->name);
        send_to_user(othusn);
        prfmsg(BOXCL6, player->name, opponent->name);
        send_to_ringside(player->ring);
        return;
    }
    prfmsg(BOXCL1, opponent->name);
    send_to_user(usrnum);
    prfmsg(BOXCL2, player->name);
    send_to_user(othusn);
    prfmsg(BOXCL3, player->name, opponent->name);
    send_to_ringside(player->ring);
}

/* 3077 */
void cmd_break(void)
{
    if (opponent == NULL) {
        prfmsg(NOONE);
        send_to_user(usrnum);
        return;
    }
    if ((opponent->flags & DOWN) || (player->flags & DOWN)) {
        prfmsg(CANTNOW);
        send_to_user(usrnum);
        return;
    }
    if (!(player->flags & CLINCHED)) {
        prfmsg(BOXCLNOT);
        send_to_user(usrnum);
        return;
    }
    if (rand() % 101 <= player->agility && rand() % 101 > opponent->agility) {
        player->flags &= ~CLINCHED;
        opponent->flags &= ~CLINCHED;
        prfmsg(BOXBRK4);
        send_to_user(usrnum);
        prfmsg(BOXBRK5, player->name);
        send_to_user(othusn);
        prfmsg(BOXBRK6, player->name);
        send_to_ringside(player->ring);
        return;
    }
    prfmsg(BOXBRK1, opponent->name);
    send_to_user(usrnum);
    prfmsg(BOXBRK2, player->name);
    send_to_user(othusn);
    prfmsg(BOXBRK3, player->name);
    send_to_ringside(player->ring);
}

/* 31ec: the command has set punch; the words after it are the location (HEAD, BODY) and the intensity (1-3) */
void cmd_punch(void)
{
    int power;
    if (opponent == NULL) {
        prfmsg(NOONE);
        send_to_user(usrnum);
        return;
    }
    if (opponent->flags & DOWN) {
        if (++players[usrnum].warnings < max_warnings) {
            prfmsg(REFWRN3);
            send_to_user(usrnum);
            prfmsg((opponent->flags & FEMALE) ? REFWRN4F : REFWRN4, player->name, opponent->name);
            send_to_others(player->ring, usrnum);
        }
        else {
            prfmsg(REFOUT3);
            send_to_user(usrnum);
            prfmsg(REFOUT4, player->name);
            send_to_others(player->ring, usrnum);
            finish_match(opponent, player, BY_LEAVING, player->ring, othusn, usrnum);
            clear_ring(player->ring);
        }
        return;
    }
    if (player->flags & DOWN) {
        prfmsg(CANTNOW);
        send_to_user(usrnum);
        return;
    }
    if (tolower(margv[0][0]) == 'h' && (player->flags & CLINCHED)) {
        prfmsg(BOXCLNH);
        send_to_user(usrnum);
        return;
    }
    if (sameto("low", margv[0]) || sameto("rab", margv[0]) || sameto("kid", margv[0])) {
        if (++players[usrnum].warnings < max_warnings) {
            prfmsg(REFWRN5);
            send_to_user(usrnum);
            prfmsg(REFWRN6, player->name, opponent->name);
            send_to_others(player->ring, usrnum);
        }
        else {
            prfmsg(REFOUT5);
            send_to_user(usrnum);
            prfmsg(REFOUT6, player->name);
            send_to_others(player->ring, usrnum);
            finish_match(opponent, player, BY_LEAVING, player->ring, othusn, usrnum);
            clear_ring(player->ring);
            return;
        }
    }
    if (player->skill <= punches[punch].needs_skill) {
        prfmsg(BXNOSKL);
        send_to_user(usrnum);
        return;
    }
    if (player->strength <= punches[punch].needs_strength) {
        prfmsg(BXNOSTR);
        send_to_user(usrnum);
        return;
    }
    if (player->agility <= punches[punch].needs_agility) {
        prfmsg(BXNOAG);
        send_to_user(usrnum);
        return;
    }
    switch (opponent->defense) {
    case NO_DEFENSE:
        defend_chance = 0;
        break;
    case BLOCKING:
        defend_chance = opponent->agility;
        break;
    case DODGING:
        defend_chance = opponent->agility;
        break;
    }
    if (opponent->flags & STUNNED)
        defend_chance -= 20;
    defend_chance = rand() % 101 < 10 ? 0 : defend_chance;
    hit_chance = player->skill;
    hit_chance += punches[punch].accuracy;
    if (margc >= 2) {
        switch (toupper(margv[1][0])) {
        case 'H':
            hit_chance -= 20;
            break;
        case 'B':
            hit_chance += 20;
            break;
        default:
            prfmsg(BOXILOC);
            send_to_user(usrnum);
            return;
        }
    }
    power = punches[punch].damage + player->strength / 10;
    if (margc == 3) {
        switch (toupper(margv[2][0])) {
        case '1':
            power /= 2;
            break;
        case '2':
            power *= 1;
            --player->strength;
            break;
        case '3':
            power *= 2;
            player->strength -= 3;
            break;
        default:
            prfmsg(BOXIPWR);
            send_to_user(usrnum);
            return;
        }
    }
    else
        --player->strength;
    ++player->thrown;
    if (rand() % 101 <= hit_chance) {
        if (rand() % 101 > defend_chance)
            land_punch(power);
        else {
            switch (opponent->defense) {
            case BLOCKING:
                --opponent->endurance;
                ++player->damage;
                break;
            case DODGING:
                if (opponent->strength > 0)
                    --opponent->strength;
                else {
                    prfmsg(BOXNODGD);
                    send_to_user(othusn);
                    prfmsg(BOX2TIRE, opponent->name);
                    send_to_all(player->ring);
                    opponent->defense = NO_DEFENSE;
                }
                break;
            }
            prfmsg(AVOID2, defense_verb(opponent->defense));
            send_to_user(usrnum);
            prfmsg(AVOID1, defense_verb(opponent->defense), punches[punch].phrase);
            send_to_user(othusn);
            prfmsg(AVOID3, opponent->name, defense_verb(opponent->defense), punches[punch].phrase);
            send_to_ringside(player->ring);
        }
    }
    else {
        prfmsg(MISSED2);
        send_to_user(usrnum);
        prfmsg(MISSED1, punches[punch].phrase);
        send_to_user(othusn);
        prfmsg(MISSED3, player->name);
        send_to_ringside(player->ring);
    }
}

/* 386c */
void land_punch(SHORT power)
{
    SHORT damage;
    SHORT message;
    damage = rand() % (power + 1);
    ++player->landed;
    opponent->endurance -= damage;
    player->damage += damage;
    player->strength += punches[punch].own_strength;
    opponent->strength += punches[punch].other_strength;
    player->agility += punches[punch].own_agility;
    opponent->agility += punches[punch].other_agility;
    player->skill += punches[punch].own_skill;
    opponent->skill += punches[punch].other_skill;
    if (damage > 7) {
        message = rand() % 14 + HARD1;
        prfmsg(message, "You", opponent->name, damage, punches[punch].name);
        send_to_user(usrnum);
        prfmsg(message, player->name, "you", damage, punches[punch].name);
        send_to_user(othusn);
        prfmsg(message, player->name, opponent->name, damage, punches[punch].name);
        send_to_ringside(player->ring);
    }
    else {
        prfmsg(HITHIM, damage, opponent->name);
        send_to_user(usrnum);
        prfmsg(GOTHIT, damage, punches[punch].name, player->name);
        send_to_user(othusn);
        prfmsg(WASHIT, player->name, opponent->name, punches[punch].phrase);
        send_to_ringside(player->ring);
    }
    if (rand() % 101 <= damage || damage > opponent->endurance / 2) {
        opponent->flags |= STUNNED;
        opponent->stun_ticks += 3;
        prfmsg(STUN, opponent->name);
        send_to_all(player->ring);
        if (rand() % 101 > opponent->endurance) {
            opponent->flags |= DOWN;
            opponent->flags &= ~CLINCHED;
            player->flags &= ~CLINCHED;
            opponent->hit_by = usrnum;
            prfmsg(KNOCKDWN, opponent->name);
            send_to_all(player->ring);
            opponent->willpower -= 5;
            if (opponent->willpower < 0)
                opponent->willpower = 0;
            opponent->count = 0;
            opponent->standing = 0;
        }
    }
}

/* 3b7d */
void cmd_status(void)
{
    prfmsg(BOXREP01, player->name, rating(player->strength), player->strength / 10, rating(player->agility),
            rating(player->willpower), rating(player->skill), player->endurance);
    if (player->defense == BLOCKING)
        prfmsg(BOXREP02, "Blocking");
    else if (player->defense == DODGING)
        prfmsg(BOXREP02, "Dodging");
    else
        prfmsg(BOXREP02, "None");
    if (player->flags & DOWN)
        prfmsg(BOXREP03, "Knocked down");
    else if (player->flags & STUNNED)
        prfmsg(BOXREP03, "Stunned");
    else
        prfmsg(BOXREP03, "OK");
    send_to_user(usrnum);
}

/* 3c77 */
char *rating(SHORT value)
{
    char *word;

    if (value < 10)
        word = "Feeble";
    else if (value < 20)
        word = "Wimpy";
    else if (value < 30)
        word = "Average";
    else if (value < 40)
        word = "Good";
    else if (value < 50)
        word = "Excellent";
    else if (value < 60)
        word = "Superior";
    else if (value < 70)
        word = "Amazing";
    else if (value < 80)
        word = "Monstrous";
    else if (value < 90)
        word = "Unearthly";
    else
        word = "Supreme";
    return word;
}

/* 3cf9 */
void enter_ring(SHORT ring)
{
    int i;
    find_opponent();
    prfmsg(INTROR1 - 1 + ring);
    if (opponent != NULL) {
        prfmsg(REFRULES);
        prfmsg(ISHERE, opponent->name);
    }
    else {
        prfmsg(BOXJUSTU);
        prfmsg(BOX4HELP);
    }
    send_to_user(usrnum);
    rings[ring].round = 0;
    for (i = 0; i < 16; ++i)
        rings[ring].unused[i] = -1;
    rings[ring].ticks = PAUSE_TICKS;
    rings[ring].flags = 0;
    if (opponent != NULL) {
        prfmsg(INTORING, player->name);
        prfmsg(REFRULES);
        send_to_user(othusn);
    }
    prfmsg(ANNOUN, player->name);
    send_to_ringside(ring);
    btupmt(usrnum, '.');
    player->flags |= IN_RING;
    usrptr->substt = AT_FIGHT;
}

/* 3e1c */
void ring_tick(void)
{
    int i;
    int ring;
    Player *boxer;
    setmbk(infrm_messages);
    for (ring = 0; ring <= ring_count; ++ring) {
        round_tick(ring);
        for (boxer = players, i = 0; i < nterms + computer_count; ++boxer, ++i) {
            if (boxer->challenge_ticks)
                --boxer->challenge_ticks;
            if (in_ring(i, ring)) {
                if (rings[ring].flags & FIGHTING) {
                    if (players[i].flags & CLINCHED)
                        clinch_tick(i, ring);
                }
                else {
                    if (players[i].strength <= boxer->record.strength - 3)
                        players[i].strength += 3;
                    if (players[i].endurance <= boxer->record.endurance - 2)
                        players[i].endurance += 2;
                }
                if (boxer->stun_ticks > 0)
                    stun_tick(boxer, i);
                if (boxer->flags & DOWN)
                    count_tick(i, ring);
            }
        }
    }
    rtkick(5, ring_tick);
}

/* 3f46 */
void stun_tick(Player *boxer, SHORT channel)
{
    if (--boxer->stun_ticks <= 0) {
        boxer->stun_ticks = 0;
        boxer->flags &= ~STUNNED;
        prfmsg(STUNRECV);
        send_to_user(channel);
    }
}

/* 3f7c */
void clinch_tick(SHORT channel, SHORT ring)
{
    int i;
    players[channel].strength += 2;
    if (--rings[ring].clinch_ticks <= 0) {
        for (i = 0; i < nterms + computer_count; ++i)
            if (in_ring(i, ring))
                players[i].flags &= ~CLINCHED;
        prfmsg(REFBRK1);
        send_to_all(ring);
    }
}

/* 3ffd: the referee counts */
void count_tick(SHORT channel, SHORT ring)
{
    int winner;
    Player *boxer;
    Player *other;
    boxer = &players[channel];
    winner = boxer->hit_by;
    other = &players[winner];
    if (!in_ring(winner, ring))
        other = NULL;
    if (other == NULL) {
        prfmsg(BOXLEFT, boxer->name, boxer->name);
        send_to_all(boxer->ring);
        boxer->standing = ON_FEET;
        boxer->flags &= ~STUNNED;
        boxer->flags &= ~DOWN;
        clear_ring(ring);
    }
    else if (!(rings[ring].flags & FIGHTING)) {
        prfmsg(SAVED, boxer->name);
        send_to_all(ring);
        boxer->standing = ON_FEET;
        boxer->flags &= ~STUNNED;
        boxer->flags &= ~DOWN;
    }
    else {
        ++boxer->count;
        prfmsg(COUNT, boxer->count);
        send_to_all(ring);
        if (boxer->count == 10) {
            finish_match(other, boxer, BY_KNOCKOUT, ring, winner, channel);
            clear_ring(ring);
        }
        else if (try_to_stand(boxer) && boxer->endurance <= 0) {
            finish_match(other, boxer, BY_TKO, ring, winner, channel);
            clear_ring(ring);
            return;
        }
    }
}

/* 412c */
SHORT try_to_stand(Player *boxer)
{
    int message;
    if (rand() % 101 <= boxer->willpower) {
        if (boxer->standing >= ON_FEET) {
            boxer->standing = ON_FEET;
            boxer->flags &= ~STUNNED;
            boxer->flags &= ~DOWN;
            prfmsg(ISUP, boxer->name);
            send_to_all(boxer->ring);
            return 1;
        }
        ++boxer->standing;
    }
    else {
        if (boxer->standing > 0) {
            prfmsg(FALLEN, boxer->name);
            send_to_all(boxer->ring);
        }
        --boxer->standing;
        if (boxer->standing < 0)
            boxer->standing = 0;
    }
    switch (boxer->standing) {
    case 0:
        message = (boxer->flags & FEMALE) ? LAIDOUTF : LAIDOUT;
        break;
    case 1:
        message = ONKNEES;
        break;
    case 2:
        message = STAND;
        break;
    default:
        message = ONKNEES;
    }
    prfmsg(message, boxer->name);
    send_to_all(boxer->ring);
    return 0;
}

/* 4207 */
void round_tick(SHORT ring)
{
    int i;
    int most;
    Player *best;
    if (count_boxers(ring) < 2) {
        rings[ring].flags &= ~FIGHTING;
        return;
    }
    if (--rings[ring].ticks > 0)
        return;
    prfmsg(BOXBELL);
    send_to_all(ring);
    if (rings[ring].flags & FIGHTING) {
        prfmsg(ROUNDOVR, rings[ring].round);
        send_to_all(ring);
        rings[ring].ticks = PAUSE_TICKS;
        rings[ring].flags &= ~FIGHTING;
        prfmsg(ROUNDSTH, rings[ring].round);
        for (i = 0, most = 0, best = NULL; i < nterms + computer_count; ++i) {
            if (in_ring(i, ring)) {
                prfmsg(ROUNDST, players[i].name, players[i].thrown, players[i].landed, players[i].damage);
                if (players[i].damage > most) {
                    most = players[i].damage;
                    best = &players[i];
                }
                players[i].thrown = 0;
                players[i].landed = 0;
                players[i].damage = 0;
                players[i].flags &= ~CLINCHED;
            }
        }
        if (best != NULL)
            prfmsg(ROUNDWIN, rings[ring].round, best->name);
        send_to_all(ring);
    }
    else {
        prfmsg(ROUNDBG, ++rings[ring].round);
        send_to_all(ring);
        rings[ring].ticks = ROUND_TICKS;
        rings[ring].flags |= FIGHTING;
        for (i = 0; i < nterms; ++i)
            if (in_ring(i, ring))
                players[i].record_flags |= CHANGED;
    }
}

/* 4446: plays the computer opponents; they type commands like a user */
void computer_tick(void)
{
    int strength;
    int clinch_chance;
    int i;
    setmbk(infrm_messages);
    for (usrnum = nterms; usrnum < nterms + computer_count; ++usrnum) {
        player = &players[usrnum];
        if ((player->flags & IN_RING) && (player->flags & COMPUTER_MATCH)) {
            find_opponent();
            set_opponent(usrnum);
            if (opponent != NULL && !(opponent->flags & DOWN) && !(player->flags & DOWN)
                    && (rings[player->ring].flags & FIGHTING)) {
                clinch_chance = 0;
                if (rand() % 100 + 1 < 5) {
                    if (rand() % 100 + 1 > 35) {
                        if (player->endurance > 50) {
                            prfmsg(rand() % 15 + COOKSAY1, player->name);
                            send_to_all(player->ring);
                            clrprf();
                        }
                        else {
                            prfmsg(rand() % 7 + COHRSAY1, player->name);
                            send_to_all(player->ring);
                            clrprf();
                        }
                    }
                    else {
                        if (player->endurance > 50) {
                            prfmsg(rand() % 8 + COOKACT1, player->name);
                            send_to_all(player->ring);
                            clrprf();
                        }
                        else {
                            prfmsg(rand() % 4 + COHRACT1, player->name);
                            send_to_all(player->ring);
                            clrprf();
                        }
                    }
                }
                for (i = 0; i < player->record.attacks; ++i) {
                    if (rand() % 100 + 1 <= player->record.attack_rate && !(opponent->flags & DOWN)) {
                        strength = player->strength;
                        strcpy(input, choose_punch(player->record.punch));
                        strcat(input, choose_location(player->record.location));
                        strcat(input, choose_intensity(player->record.intensity));
                        parsin();
                        cmd_punch();
                        if (player->strength <= punches[punch].needs_strength)
                            clinch_chance = 90;
                        player->strength = strength;
                    }
                }
                if (player->flags & STUNNED)
                    clinch_chance += 20;
                if (rand() % 100 + 1 <= clinch_chance) {
                    strcpy(input, "CLI ");
                    parsin();
                    cmd_clinch();
                }
                if (player->defense == DODGING && player->strength < 20)
                    player->defense = BLOCKING;
                if (player->defense == BLOCKING && player->endurance < 20)
                    player->defense = DODGING;
                clrprf();
            }
        }
    }
    rtkick(2, computer_tick);
}

/* 4797: a favorite counts twice */
char *choose_punch(SHORT favorite)
{
    char *words[4] = {"", "JAB ", "UPPERCUT ", "HOOK "};
    int choice;
    int count = favorite == 0 ? 3 : 4;
    if ((choice = rand() % count + 1) > 3)
        choice = favorite;
    if (choice == 3 && (player->flags & CLINCHED))
        choice = 2;
    punch = choice - 1;
    return words[choice];
}

/* 47fb */
char *choose_location(SHORT favorite)
{
    char *words[3] = {"B ", "B ", "H "};
    int choice;
    int count = favorite == 0 ? 2 : 4;
    if ((choice = rand() % count + 1) > 2)
        choice = favorite;
    return words[choice];
}

/* 484d */
char *choose_intensity(SHORT favorite)
{
    char *words[4] = {"", "1 ", "2 ", "3 "};
    int choice;
    int count = favorite == 0 ? 3 : 4;
    if ((choice = rand() % count + 1) > 3)
        choice = favorite;
    return words[choice];
}

/* 4893 */
char *defense_verb(SHORT defense)
{
    char *word;

    switch (defense) {
    case BLOCKING:
        word = "blocked";
        break;
    case DODGING:
        word = "dodged";
        break;
    default:
        word = "defended";
        break;
    }
    return word;
}

/* 48b7 */
void reset_player(SHORT channel)
{
    strncpy(players[channel].userid, usaptr->userid, 30);
    strncpy(players[channel].name, players[channel].record.name, 30);
    players[channel].strength = players[channel].record.strength;
    players[channel].agility = players[channel].record.agility;
    players[channel].willpower = players[channel].record.willpower;
    players[channel].endurance = players[channel].record.endurance;
    players[channel].skill = players[channel].record.skill;
    players[channel].defense = NO_DEFENSE;
    if (channel >= nterms)
        players[channel].defense = players[channel].record.defense;
    players[channel].challenge_ticks = 0;
    players[channel].count = 0;
    players[channel].stun_ticks = 0;
    players[channel].flags &= ~CLINCHED;
    players[channel].flags &= ~STUNNED;
    players[channel].flags &= ~DOWN;
    players[channel].flags &= ~IN_RING;
    players[channel].standing = ON_FEET;
    players[channel].thrown = 0;
    players[channel].landed = 0;
    players[channel].damage = 0;
    players[channel].warnings = 0;
    players[channel].opponent = -1;
    players[channel].hit_by = -1;
}

/* 4aac */
void create_record(void)
{
    strcpy(player->record.userid, usaptr->userid);
    strcpy(player->record.name, usaptr->userid);
    player->record.strength = start_strength;
    player->record.agility = start_agility;
    player->record.willpower = start_willpower;
    player->record.endurance = start_endurance;
    player->record.skill = start_skill;
    player->record.points = start_points;
    player->record.wins = 0;
    player->record.losses = 0;
    player->record.knockouts = 0;
    player->record.tkos = 0;
    player->record.score = 0;
    player->record.punch = 0;
    player->record.attack_rate = 50;
    player->record.attacks = 1;
    player->record.location = 0;
    player->record.intensity = 2;
    player->record.defense = NO_DEFENSE;
}

/* 4bb7: sets opponent and othusn to the opponent that is noted for the channel */
void set_opponent(SHORT channel)
{
    opponent = NULL;
    othusn = -1;
    if (players[channel].opponent >= 0 && players[channel].opponent < nterms + computer_count
            && players[channel].opponent != usrnum) {
        if (in_ring(players[channel].opponent, players[channel].ring)) {
            othusn = players[channel].opponent;
            opponent = &players[othusn];
        }
        else
            players[channel].opponent = -1;
    }
}

/* 4c85: looks for somebody else in the player's ring */
void find_opponent(void)
{
    int i;
    player->opponent = -1;
    opponent = NULL;
    othusn = -1;
    for (i = 0; i < nterms + computer_count; ++i) {
        if (i != usrnum && in_ring(i, player->ring)) {
            othusn = i;
            opponent = &players[othusn];
            player->opponent = othusn;
            break;
        }
    }
}

/* 4d08 */
void send_to_all(SHORT ring)
{
    int i;
    for (i = 0; i < nterms; ++i)
        if (at_ringside(i, ring) || in_ring(i, ring))
            send_to_user(i);
    clrprf();
}

/* 4d4c */
void send_to_others(SHORT ring, SHORT channel)
{
    int i;
    for (i = 0; i < nterms; ++i)
        if ((at_ringside(i, ring) || in_ring(i, ring)) && i != channel)
            send_to_user(i);
    clrprf();
}

/* 4d9d */
void send_to_ringside(SHORT ring)
{
    int i;
    for (i = 0; i < nterms; ++i)
        if (at_ringside(i, ring))
            send_to_user(i);
    clrprf();
}

/* 4dd2 */
void send_to_user(SHORT channel)
{
    if (channel < nterms && usroff(channel)->state == module_number)
        outprf(channel);
    else
        clrprf();
}

/* 4e13 */
void finish_match(Player *winner, Player *loser, SHORT how, SHORT ring, SHORT winner_channel, SHORT loser_channel)
{
    int old_division;
    int division;
    int climbed;
    LONG points;
    int winner_division;
    int loser_division;
    winner_division = division_of(winner->record.score);
    loser_division = division_of(loser->record.score);
    if (loser_channel < nterms)
        points = match_points(winner_division, loser->record.wins, loser->record.losses, loser_division);
    else if (winner_division > loser_division)
        points = 0;
    else if (winner_division < loser_division)
        points = loser->record.points * 2L;
    else
        points = loser->record.points;
    ++winner->record.wins;
    ++loser->record.losses;
    if (how == BY_KNOCKOUT)
        ++winner->record.knockouts;
    else if (how == BY_TKO)
        ++winner->record.tkos;
    old_division = winner_division;
    division = division_of(winner->record.score + points);
    climbed = division - old_division;
    if (climbed > 1) {
        division = old_division + 1;
        points = divisions[division + 1].score - 1 - winner->record.score;
    }
    if (winner_channel < nterms)
        winner->record.score += points;
    switch (how) {
    case BY_KNOCKOUT:
        prfmsg(THEWINNA, winner->name, loser->name);
        send_to_all(ring);
        prfmsg(KO2, winner->name);
        send_to_user(loser_channel);
        prfmsg(KO1, loser->name, points);
        break;
    case BY_TKO:
        prfmsg(BOXTKO, winner->name, loser->name);
        send_to_all(ring);
        prfmsg(TKO2, winner->name);
        send_to_user(loser_channel);
        prfmsg(TKO1, loser->name, points);
        break;
    case BY_LEAVING:
    case BY_HANGUP:
        prfmsg(KO1, loser->name, points);
        break;
    }
    if (division != old_division && winner_channel < nterms) {
        winner->record.points += divisions[division].bonus;
        prfmsg(BOXNEWDV, divisions[division].name, divisions[division].bonus);
    }
    send_to_user(winner_channel);
    rings[winner->ring].round = 0;
}

/* 5047: what beating a user is worth */
LONG match_points(SHORT division, SHORT wins, SHORT losses, SHORT loser_division)
{
    LONG points;
    if ((points = wins - losses) <= 0)
        points = minimum_points;
    if (division < loser_division)
        points *= 2;
    return points;
}

/* 5071 */
SHORT division_of(LONG score)
{
    int i = DIVISIONS - 1;
    if (score <= 0)
        return 0;
    while (score < divisions[i].score) {
        --i;
        if (i < 0)
            return 0;
    }
    return i;
}

/* 509b */
SHORT count_boxers(SHORT ring)
{
    int i;
    int count;
    for (i = 0, count = 0; i < nterms + computer_count; ++i)
        if (in_ring(i, ring))
            ++count;
    return count;
}

/* 50d6 */
SHORT at_ringside(SHORT channel, SHORT ring)
{
    if (channel < nterms && usroff(channel)->state == module_number && usroff(channel)->substt == AT_RINGSIDE
            && players[channel].ring == ring)
        return 1;
    return 0;
}

/* 5134 */
SHORT in_ring(SHORT channel, SHORT ring)
{
    if ((players[channel].flags & IN_RING) && players[channel].ring == ring)
        return 1;
    return 0;
}

/* 516c */
void clear_ring(SHORT ring)
{
    int i;
    for (i = 0; i < nterms + computer_count; ++i) {
        if (in_ring(i, ring)) {
            if (i < nterms) {
                usroff(i)->substt = AT_RING_MENU;
                usroff(i)->crdrat = mmucrr;
                btupmt(i, 0);
            }
            players[i].flags &= ~IN_RING;
            players[i].flags &= ~COMPUTER_MATCH;
            prfmsg(BOXCHSRS);
            send_to_user(i);
        }
    }
    clrprf();
}

/* 5208 */
void gym_input(void)
{
    if (margc == 0)
        prf(" ");
    else if (sameas(input, "X")) {
        if (player->record_flags & CHANGED) {
            if (dfaQueryEQ(usaptr->userid, 0)) {
                dfaAbsRec(NULL, 0);
                dfaUpdate(&player->record);
            }
            player->record_flags &= ~CHANGED;
        }
        usrptr->substt = AT_MENU;
        prfmsg(BOXSMNU);
        send_to_user(usrnum);
        btupmt(usrnum, 0);
        return;
    }
    else if (margc == 1 && (sameas(input, "HELP") || sameas(input, "?")))
        prfmsg(GYMCMNDS);
    else if (sameas(margv[0], "help"))
        cmd_help();
    else if (sameas(margv[0], "stat"))
        show_stats();
    else if (sameas(margv[0], "name"))
        cmd_name();
    else if (sameas(margv[0], "inc"))
        increase_stat();
    else if (sameas(margv[0], "dec"))
        decrease_stat();
    else
        prfmsg(GYMCMNDS);
    prfmsg(BOXSPTS, player->record.points);
    send_to_user(usrnum);
}

/* 5406 */
void show_stats(void)
{
    prfmsg(BOXCSTAT, player->record.name, player->record.strength, rating(player->record.strength),
            player->record.strength / 10, player->record.agility, rating(player->record.agility),
            player->record.willpower, rating(player->record.willpower), player->record.skill,
            rating(player->record.skill), player->record.endurance);
    prfmsg(BOXREC1, player->record.name, divisions[division_of(player->record.score)].name);
    prfmsg(BOXREC3, l2as(player->record.score), player->record.wins, player->record.losses, player->record.knockouts,
            player->record.tkos);
}

/* 5521 */
void increase_stat(void)
{
    int amount;
    if (margc != 3 || isalpha(margv[2][0]) || (amount = atoi(margv[2])) < 0) {
        prfmsg(GYMINC);
        send_to_user(usrnum);
        return;
    }
    if (amount > player->record.points) {
        prfmsg(BOXNTENF);
        send_to_user(usrnum);
        return;
    }
    if (sameas(margv[1], "st")) {
        if (player->record.strength + amount > 100) {
            prfmsg(BOX2MUCH);
            send_to_user(usrnum);
            return;
        }
        player->record.strength += amount;
    }
    else if (sameas(margv[1], "ag")) {
        if (player->record.agility + amount > 100) {
            prfmsg(BOX2MUCH);
            send_to_user(usrnum);
            return;
        }
        player->record.agility += amount;
    }
    else if (sameas(margv[1], "wp")) {
        if (player->record.willpower + amount > 100) {
            prfmsg(BOX2MUCH);
            send_to_user(usrnum);
            return;
        }
        player->record.willpower += amount;
    }
    else if (sameas(margv[1], "bs")) {
        if (player->record.skill + amount > 100) {
            prfmsg(BOX2MUCH);
            send_to_user(usrnum);
            return;
        }
        player->record.skill += amount;
    }
    else if (sameas(margv[1], "ed"))
        player->record.endurance += amount;
    else {
        prfmsg(GYMATTR);
        send_to_user(usrnum);
        return;
    }
    player->record.points -= amount;
    prfmsg(BOXADD, amount);
    send_to_user(usrnum);
    player->record_flags |= CHANGED;
}

/* 5769 */
void decrease_stat(void)
{
    int amount;
    if (margc != 3 || isalpha(margv[2][0]) || (amount = atoi(margv[2])) < 0) {
        prfmsg(GYMDEC);
        send_to_user(usrnum);
        return;
    }
    if (sameas(margv[1], "st")) {
        if (player->record.strength - amount < lowest_stat) {
            prfmsg(BOX2LTLE, lowest_stat);
            send_to_user(usrnum);
            return;
        }
        player->record.strength -= amount;
    }
    else if (sameas(margv[1], "ag")) {
        if (player->record.agility - amount < lowest_stat) {
            prfmsg(BOX2LTLE, lowest_stat);
            send_to_user(usrnum);
            return;
        }
        player->record.agility -= amount;
    }
    else if (sameas(margv[1], "wp")) {
        if (player->record.willpower - amount < lowest_stat) {
            prfmsg(BOX2LTLE, lowest_stat);
            send_to_user(usrnum);
            return;
        }
        player->record.willpower -= amount;
    }
    else if (sameas(margv[1], "bs")) {
        if (player->record.skill - amount < lowest_stat) {
            prfmsg(BOX2LTLE, lowest_stat);
            send_to_user(usrnum);
            return;
        }
        player->record.skill -= amount;
    }
    else if (sameas(margv[1], "ed")) {
        if (player->record.endurance - amount < lowest_stat) {
            prfmsg(BOX2LTLE, lowest_stat);
            send_to_user(usrnum);
            return;
        }
        player->record.endurance -= amount;
    }
    else {
        prfmsg(GYMATTR);
        send_to_user(usrnum);
        return;
    }
    player->record.points += amount;
    prfmsg(BOXDROP, amount);
    send_to_user(usrnum);
    player->record_flags |= CHANGED;
}

/* 5a05: the form of the current editor session, as text */
char *editor_template(void)
{
    switch (fsdusr->amode) {
    case 1:
        return getasc(fsdusr->tmpmsg);
    case -1:
        return getmsg(fsdusr->tmpmsg);
    }
    return NULL;
}

/* 5a48: the number of a computer opponent is shown but cannot be changed */
void protect_number(void)
{
    fsdscb->flddat[0].flags |= FFFAVD;
}

/* 5a57 */
void editor_done(SHORT save)
{
    setmbk(infrm_messages);
    usrptr->state = module_number;
    if (fsdscb->chgcnt == 0)
        prfmsg(BOXNOCH);
    else if (!save)
        prfmsg(BOXQUIT);
    else if (!registered)
        prf("Sorry, in testdrive mode you can only look. not change.\r");
    else {
        dfaSetBlk(computer_db);
        strncpy(players[usrnum].record.userid, "* RingMasters *", 29);
        fsdfxt(1, players[usrnum].record.name, 30);
        players[usrnum].record.strength = atoi(fsdnan(3));
        players[usrnum].record.agility = atoi(fsdnan(6));
        players[usrnum].record.willpower = atoi(fsdnan(9));
        players[usrnum].record.endurance = atoi(fsdnan(14));
        players[usrnum].record.skill = atoi(fsdnan(11));
        players[usrnum].record.punch = fsdord(4);
        players[usrnum].record.attack_rate = atoi(fsdnan(5));
        players[usrnum].record.attacks = atoi(fsdnan(8));
        players[usrnum].record.location = fsdord(7);
        players[usrnum].record.points = atoi(fsdnan(13));
        players[usrnum].record.intensity = fsdord(10);
        players[usrnum].record.defense = fsdord(12);
        players[usrnum].record.wins = 0;
        players[usrnum].record.losses = 0;
        players[usrnum].record.knockouts = 0;
        players[usrnum].record.tkos = 0;
        players[usrnum].record.score = divisions[fsdord(2)].score;
        players[usrnum].record.number = atoi(fsdnan(0));
        if (players[usrnum].record_flags & EXISTING)
            dfaUpdate(&players[usrnum].record);
        else
            dfaInsert(&players[usrnum].record);
        prfmsg(BOXSAVE);
    }
    dfaSetBlk(boxer_db);
    memset(&players[usrnum].record, 0, sizeof(Record));
    strcpy(players[usrnum].record.userid, usaptr->userid);
    dfaAcqEQ(&players[usrnum].record, usaptr->userid, 0);
    reset_player(usrnum);
    usrptr->substt = GETBACK;
    btuinj(usrnum, CRSTG);
}

/* 5dc1 */
INT editor_verify(INT field, char *answer)
{
    if (field == 1 && *answer == '\0') {
        strcpy(fsdemg, "Name is required.");
        fsdouc('\r');
        return VFYREJ;
    }
    return vfyadn(field, answer);
}

/* 5e02: puts the player's record into vdatmp, for the editor */
void editor_answers(void)
{
    char *punch_names[4] = {"NONE", "JAB", "UPPERCUT", "HOOK"};
    char *location_names[3] = {"NONE", "BODY", "HEAD"};
    char *intensity_names[3] = {"LIGHT", "HARD", "HAYMAKER"};
    char *defense_names[3] = {"NONE", "DODGING", "BLOCKING"};
    sprintf(vdatmp, editor_format, computer_number, '\0', player->record.name, '\0',
            divisions[division_of(player->record.score)].name, '\0', player->record.strength, '\0',
            punch_names[player->record.punch], '\0', player->record.attack_rate, '\0', player->record.agility, '\0',
            location_names[player->record.location], '\0', player->record.attacks, '\0', player->record.willpower, '\0',
            intensity_names[player->record.intensity], '\0', player->record.skill, '\0',
            defense_names[player->record.defense], '\0', player->record.points, '\0', player->record.endurance, '\0');
}

/* 5f5c */
void editor_input(void)
{
    if (margc == 0) {
        prfmsg(BOXEDIT);
        send_to_user(usrnum);
        return;
    }
    switch (toupper(margv[0][0])) {
    case 'A':
        dfaSetBlk(computer_db);
        if (dfaAcqHI(NULL, 1))
            computer_number = ((Record *)computer_db->data)->number + 1;
        else
            computer_number = 1;
        create_record();
        player->record.name[0] = '\0';
        player->record_flags &= ~EXISTING;
        if ((usaptr->ansifl & ANSON) && usaptr->scnfse >= 23 && usaptr->scnwid >= 80) {
            fsdroom(RMAN, editor_fields, 1);
            editor_answers();
            fsdapr(vdaptr, vdasiz, vdatmp);
            fsdbkg(editor_template());
            protect_number();
            fsdego(editor_verify, editor_done);
            outprf(usrnum);
        }
        else {
            btuoes(usrnum, 1);
            prfmsg(RMNANHLP);
            usrptr->substt = RMNANHLP;
        }
        break;
    case 'M':
        prfmsg(usrptr->substt = BOXMODID);
        send_to_user(usrnum);
        break;
    case 'D':
        prfmsg(usrptr->substt = BOXDELID);
        send_to_user(usrnum);
        break;
    case 'X':
        usrptr->substt = AT_MENU;
        prfmsg(BOXSMNU);
        send_to_user(usrnum);
        break;
    default:
        prfmsg(BOXEDIT);
        send_to_user(usrnum);
    }
}

/* 6175 */
void modify_input(void)
{
    if (margc == 0 || isalpha(margv[0][0])) {
        if (sameas(input, "x"))
            prfmsg(usrptr->substt = BOXEDIT);
        else
            prfmsg(BOXMODID);
        send_to_user(usrnum);
        return;
    }
    dfaSetBlk(computer_db);
    computer_number = atoi(margv[0]);
    if (dfaAcqEQ(&player->record, &computer_number, 1)) {
        player->record_flags |= EXISTING;
        if ((usaptr->ansifl & ANSON) && usaptr->scnfse >= 23 && usaptr->scnwid >= 80) {
            fsdroom(RMAN, editor_fields, 1);
            editor_answers();
            fsdapr(vdaptr, vdasiz, vdatmp);
            fsdbkg(editor_template());
            protect_number();
            fsdego(editor_verify, editor_done);
            outprf(usrnum);
        }
        else {
            btuoes(usrnum, 1);
            prfmsg(RMNANHLP);
            usrptr->substt = RMNANHLP;
        }
    }
    else {
        prfmsg(BOXERNTF, computer_number);
        prfmsg(BOXMODID);
        send_to_user(usrnum);
    }
}

/* 6331 */
void delete_input(void)
{
    if (margc == 0 || isalpha(margv[0][0])) {
        if (sameas(input, "x"))
            prfmsg(usrptr->substt = BOXEDIT);
        else
            prfmsg(BOXDELID);
        send_to_user(usrnum);
        return;
    }
    dfaSetBlk(computer_db);
    computer_number = atoi(margv[0]);
    if (dfaAcqEQ(NULL, &computer_number, 1)) {
        dfaDelete();
        prfmsg(BOXDELOK, computer_number);
        prfmsg(usrptr->substt = BOXEDIT);
    }
    else {
        prfmsg(BOXERNTF, computer_number);
        prfmsg(BOXDELID);
    }
    send_to_user(usrnum);
}

/* 643d */
GBOOL module_logon(void)
{
    static unsigned char logon_counter = 0;
    if (logon_ads) {
        if (++logon_counter % logon_ad_interval == 0) {
            logon_counter = 0;
            setmbk(infrm_messages);
            prfmsg(rand() % 2 + BOXLOGN1);
            outprf(usrnum);
            prf("\0");
        }
    }
    return 0;
}

/* 64b0 */
void module_hangup(void)
{
    setmbk(infrm_messages);
    dfaSetBlk(boxer_db);
    player = &players[usrnum];
    if (in_ring(usrnum, player->ring)) {
        set_opponent(usrnum);
        prfmsg(BOXHUP, player->name);
        send_to_all(player->ring);
        clrprf();
        if (opponent != NULL) {
            finish_match(opponent, player, BY_HANGUP, player->ring, othusn, usrnum);
            if (othusn >= nterms) {
                players[othusn].ring = 0;
                players[othusn].flags &= ~IN_RING;
                players[othusn].flags &= ~COMPUTER_MATCH;
            }
        }
    }
    if (player->record_flags & CHANGED) {
        if (dfaQueryEQ(usaptr->userid, 0)) {
            dfaAbsRec(NULL, 0);
            strcpy(player->record.userid, usaptr->userid);
            dfaUpdate(&player->record);
        }
    }
    memset(&player->record, 0, sizeof(Record));
    memset(player, 0, sizeof(Player));
}

/* 6633 */
void module_delete_user(char *userid)
{
    dfaSetBlk(boxer_db);
    if (dfaAcqEQ(NULL, userid, 0))
        dfaDelete();
}

/* 6661: the help text for terminals without ANSI has been sent; now the editor can start */
void module_status(void)
{
    if (status == 5 && usrptr->substt == RMNANHLP) {
        setmbk(infrm_messages);
        fsdroom(RMNAN, editor_fields, 0);
        editor_answers();
        fsdapr(vdaptr, vdasiz, vdatmp);
        editor_template();
        protect_number();
        fsdego(editor_verify, editor_done);
        btuoes(usrnum, 0);
        outprf(usrnum);
    }
    else
        dfsthn();
}

/* 670a */
void module_shutdown(void)
{
    clsmsg(infrm_messages);
    dfaClose(boxer_db);
    dfaClose(computer_db);
}

/* 672f */
void module_midnight(void)
{
    DemoRecord demo;
    usrnum = -1;
    if (!registered) {
        stzcpy(demo.userid, "*INFRM PARAMETER RECORD*", 30);
        stzcpy(demo.module, "INFRM", 25);
        dfaSetBlk(genbb);
        if (dfaAcqEQ(&demo, &demo, 0)) {
            ++demo.days_used;
            dfaUpdateV(&demo, sizeof(DemoRecord));
        }
    }
}

/* 67ae */
void send_expiration_notice(void)
{
    struct message notice;
    clrprf();
    prfmsg(NOTREG);
    memset(&notice, 0, sizeof(struct message));
    notice.forum = EMLID;
    strcpy(notice.to, "Sysop");
    strcpy(notice.from, "IN:infinet@gcomm.com");
    strcpy(notice.history, "* Expiration Notice *");
    strcpy(notice.topic, "Ringmasters Demo");
    simpsnd(&notice, prfbuf, NULL);
    clrprf();
}
