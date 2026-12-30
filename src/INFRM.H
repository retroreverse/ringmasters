/* INFRM.H: records, variables and functions of RingMasters for Worldgroup (INFRM.DLL, DOS and NT).
 *
 * The names are ours: they come from the text the module prints next to a field (INFRM.MSG) and from what the code does
 * with it.  Something called `unused...` is read by no function of the DLL.
 */
#ifndef INFRM_H
#define INFRM_H

#define VERSION        "5.0"

#define MAX_RINGS      10
#define COMMANDS       21
#define PUNCHES        7
#define TOPICS         58
#define DIVISIONS      9

/* Player.defense and Record.defense */
#define NO_DEFENSE     0
#define BLOCKING       1
#define DODGING        2

/* Player.flags */
#define IN_RING        1
#define STUNNED        2
#define DOWN           4
#define CLINCHED       8
#define FEMALE         16
#define COMPUTER_MATCH 32           /* one of the two is a computer opponent */

/* Player.record_flags */
#define LOADED         1
#define CHANGED        2            /* has to be written back */
#define EXISTING       4            /* the editor changes a computer opponent that is on file */

/* Player.standing: how far a boxer who was knocked down has come */
#define ON_FEET        2

/* Ring.flags */
#define FIGHTING       1            /* clear between rounds */

/* finish_match(): how it ended */
#define BY_KNOCKOUT    1
#define BY_TKO         2
#define BY_LEAVING     3
#define BY_HANGUP      4

/* usrptr->substt; the computer opponent editor uses its message numbers */
#define AT_ENTRY       0
#define AT_MENU        1
#define AT_RULES       2
#define AT_GYM         3
#define AT_RINGSIDE    4
#define AT_RING_MENU   5
#define AT_FIGHT       6

#define ROUND_TICKS    17           /* length of a round; ring_tick() runs every 5 seconds */
#define PAUSE_TICKS    7
#define CLINCH_TICKS   4
#define MAX_DEMO_DAYS  7

typedef struct {                    /* one form for a channel's own fighter and for a computer opponent, 100 bytes */
    char userid[30];                /*   key 0 of INFRMUSR.DAT */
    char name[30];
    SHORT strength;
    SHORT agility;
    SHORT willpower;
    SHORT endurance;
    SHORT skill;
    SHORT points;                   /*   to spend in the gym; for a computer opponent, what beating it is worth */
    SHORT wins;
    SHORT losses;
    SHORT knockouts;
    SHORT tkos;
    LONG score;                     /*   key 1 of INFRMUSR.DAT */
    SHORT number;                   /*   key 1 of INFRMCGO.DAT */
    /* the rest is the strategy of a computer opponent */
    SHORT punch;
    SHORT attack_rate;              /*   percent */
    SHORT location;
    SHORT intensity;
    SHORT defense;
    SHORT attacks;                  /*   per turn */
    SHORT unused;
} Record;

typedef struct {                    /* one per channel, then one per ring for its computer opponent */
    SHORT ring;
    char userid[30];
    char name[30];
    SHORT strength;                 /*   the five abilities, as they are at the moment */
    SHORT agility;
    SHORT willpower;
    SHORT endurance;
    SHORT skill;
    SHORT defense;
    SHORT count;                    /*   the referee's */
    INT opponent;                   /*   index in players, -1: none */
    INT hit_by;                     /*   who knocked this boxer down */
    SHORT stun_ticks;
    SHORT standing;
    SHORT flags;
    SHORT record_flags;
    SHORT warnings;
    SHORT challenge_ticks;          /*   until somebody else may challenge this user */
    SHORT thrown;                   /*   this round */
    SHORT landed;
    SHORT damage;
    Record record;
} Player;

typedef struct {
    char name[30];
    SHORT round;
    SHORT ticks;                    /*   until the round or the pause is over */
    SHORT clinch_ticks;
    SHORT flags;
    SHORT unused[16];
} Ring;

typedef struct {                    /* commands[], found by the first three letters */
    char *name;
    void (*run)(void);
    SHORT needs_credits;
    SHORT at_ringside;              /*   also for those who only watch */
    SHORT between_rounds;
    SHORT punch;                    /*   index in punches */
} Command;

typedef struct {                    /* punches[] */
    char *name;
    char *phrase;
    SHORT unused1;
    SHORT needs_skill;
    SHORT needs_strength;
    SHORT needs_agility;
    SHORT accuracy;                 /*   percent, on top of the boxer's skill */
    SHORT unused2;
    SHORT unused3;
    SHORT damage;
    SHORT own_strength;             /*   what a hit adds to both boxers' abilities */
    SHORT other_strength;
    SHORT own_agility;
    SHORT other_agility;
    SHORT unused4;
    SHORT unused5;
    SHORT own_skill;
    SHORT other_skill;
} Punch;

typedef struct {                    /* topics[] */
    char *name;
    SHORT message;
} Topic;

typedef struct {                    /* divisions[], lightest first */
    char *name;
    LONG score;                     /*   it starts at this score */
    SHORT bonus;                    /*   points for getting there */
} Division;

typedef struct {                    /* demo counter in the BBS's generic database */
    char userid[30];
    char module[25];
    SHORT days_used;
    char unused[50];
} DemoRecord;

typedef struct {
    char *name;
    char *description;
    char matrix[10][10];
} ActivationRecord;

/* ---- INFRM.C ---- */
void EXPORT init__infrm(void);
GBOOL module_input(void);
void ring_menu_input(void);
void show_menu(void);
void show_ring_menu(void);
Command *find_command(char *text, Command *table, SHORT count);
void run_command(void);
void show_ring(void);
void cmd_help(void);
void rules_input(void);
void cmd_top(void);
void show_division(SHORT count, LONG high, LONG low, SHORT heaviest);
void cmd_record(void);
void cmd_say(void);
void cmd_action(void);
void cmd_name(void);
void cmd_challenge(void);
SHORT find_user(char *name);
void cmd_list(void);
void cmd_dodge(void);
void cmd_block(void);
void cmd_clinch(void);
void cmd_break(void);
void cmd_punch(void);
void land_punch(SHORT power);
void cmd_status(void);
char *rating(SHORT value);
void enter_ring(SHORT ring);
void ring_tick(void);
void stun_tick(Player *boxer, SHORT channel);
void clinch_tick(SHORT channel, SHORT ring);
void count_tick(SHORT channel, SHORT ring);
SHORT try_to_stand(Player *boxer);
void round_tick(SHORT ring);
void computer_tick(void);
char *choose_punch(SHORT favorite);
char *choose_location(SHORT favorite);
char *choose_intensity(SHORT favorite);
char *defense_verb(SHORT defense);
void reset_player(SHORT channel);
void create_record(void);
void set_opponent(SHORT channel);
void find_opponent(void);
void send_to_all(SHORT ring);
void send_to_others(SHORT ring, SHORT channel);
void send_to_ringside(SHORT ring);
void send_to_user(SHORT channel);
void finish_match(Player *winner, Player *loser, SHORT how, SHORT ring, SHORT winner_channel, SHORT loser_channel);
LONG match_points(SHORT division, SHORT wins, SHORT losses, SHORT loser_division);
SHORT division_of(LONG score);
SHORT count_boxers(SHORT ring);
SHORT at_ringside(SHORT channel, SHORT ring);
SHORT in_ring(SHORT channel, SHORT ring);
void clear_ring(SHORT ring);
void gym_input(void);
void show_stats(void);
void increase_stat(void);
void decrease_stat(void);
char *editor_template(void);
void protect_number(void);
void editor_done(SHORT save);
INT editor_verify(INT field, char *answer);
void editor_answers(void);
void editor_input(void);
void modify_input(void);
void delete_input(void);
GBOOL module_logon(void);
void module_hangup(void);
void module_delete_user(char *userid);
void module_status(void);
void module_shutdown(void);
void module_midnight(void);
void send_expiration_notice(void);

/* ---- ACTVCODE.C ---- */
int check_activation(char *name, char *password);
char *decode_activation(ActivationRecord *record, unsigned char *key);
ActivationRecord *find_activation(char *name, ActivationRecord *records, int count);
#endif
