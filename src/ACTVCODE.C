/* ACTVCODE.C: the vendor's activation check, the same source in all of its modules.
 * The table below is the vendor's own; do not publish this file. */
#include "gcomm.h"
#include "majorbbs.h"
#include "gcspsrv.h"
#include "infrm.h"

ActivationRecord activation_records[18] = {
        {"INFBB", "Big Brother",
                {"E36984K9AI", "S9R4G1UA85", "475F7UA68P", "1A3D4G6H7J", "735H8D31S9", "7EI2C8B5TK", "8T6N3LJH42",
                        "86TE35HU53", "8L9J8F4D1A", "AEI7O3U135"}},
        {"INFCT", "Cybertank",
                {"B4HG3Y6VK2", "J84527HWY9", "T8LHK59PE7", "274P7I5W2J", "8B0FN5Y423", "2GB5J9M028", "T7YKD747KA",
                        "K499JV3K72", "74XZ76KPA4", "B62K4J1AWU"}},
        {"INFDOC", "The Doctor",
                {"B4HG6R5VH1", "L8F64M3P21", "L7S294E587", "S63D682NGJ", "8A2LEG7DF3", "5HA62734E8", "2897G73MDA",
                        "256PN73L81", "85TR729PA2", "KD357T2AC9"}},
        {"INFFM", "Form Manager",
                {"7485K34E9P", "849PLE7345", "KF8345FSDA", "38D4D37STP", "STR83561NL", "EGBDF23458", "FINE31485W",
                        "IF7343S2RS", "2S6T8R3NG4", "63TE94M5N6"}},
        {"INFFS", "Flower Shop",
                {"839DL244YB", "5TA782NL0C", "CLB39Y2R5S", "S2ITD1672P", "GK5ED7UX24", "I95DL8Q2MF", "JA6DWI8ECW",
                        "1W284DSJTQ", "W4F94JD2W1", "74JW39T6TS"}},
        {"INFIB", "Infibase",
                {"43J21KBEST", "S8T5R9N2G1", "8S2T4R3N9G", "T3JSE2781Q", "HL6F48VY35", "J16F59R3N4", "KB5E3J9EW2",
                        "2X395D7KSA", "L2G15KW1R2", "95KE31S754"}},
        {"INFRM", "Ringmasters",
                {"2HJ73KE3BY", "XBF7JGX5A5", "S3T1T93CLK", "E4621DLE2F", "53YW8CE4LG", "GL3P7MD49J", "D9LM362BKJ",
                        "BW4G28BHEW", "K3264J8BA5", "L54FK74823"}},
        {"INFUC", "User Commissions",
                {"4HJ15KG3B2", "SC4193CLA5", "T6S3793BGC", "E3471FTS2S", "535678453G", "EF245LD59I", "T1437PRNTL",
                        "ASD372D9ES", "921LFK53A1", "F74RG42E37"}},
        {"INFWW", "Who's Who",
                {"4HJ13KG5C7", "9R7UI2LE42", "T6S5W42CMD", "Q3852GSI3S", "53R956W7UG", "7RK249F13G", "FM2Q8LD59I",
                        "C0LN287ATJ", "ASDF37DIEW", "Y74RG74D28"}},
        {"JABFF", "Food Fight",
                {"I95DL8Q2MF", "JA6DWI8ECW", "1W284DSJTQ", "W4F94JD2W1", "74JW39T6TS", "Y97IQ4ES40", "K1J4I8N3L0",
                        "L6S8F3G9K0", "3FI2UT1A52", "TA82J3F0TS"}},
        {"JABGF", "Gun Fighter",
                {"H82EISP14F", "F418PSIE2H", "3FI2UT1A57", "74JW39T6K5", "WCE8IFW6A5", "L9IK432JWI", "MW2Q8LD593",
                        "KE4UI82L1R", "R74UIEKL37", "28IYHKJ4TD"}},
        {"JABTT", "Teleconference Trivia",
                {"J73FTSN25G", "G525SRHF3K", "75A2RST247", "5KJ83R2685", "STN6932BC3", "MKL39DJ63S", "K8SK374532",
                        "5R6924D32R", "8345ES5726", "4324G56YND"}},
        {"PALCE", "Socrates",
                {"7463k269FG", "GTRK42P964", "9HTW25PKSB", "A5PY734HBK", "DJ592KFGPQ", "XTS482HGK9", "EH47KCD82Z",
                        "ZW3852KLBS", "59HK2DT5L2", "B6H7K9L36P"}},
        {"PALDV", "Document Viewer",
                {"6394L25F6J", "763FAU6254", "JG7434KTDB", "47E3F28PRC", "CAB72639ML", "FHCEK36958", "GJMF92475W",
                        "KSRT73G9RS", "3YCBDK3NL2", "52STG3N8P6"}},
        {"PALFM", "Form Manager",
                {"7485K34E9P", "849PLE7345", "KF8345FSDA", "38D4D37STP", "STR83561NL", "EGBDF23458", "FINE31485W",
                        "IF7343S2RS", "2S6T8R3NG4", "63TE94M5N6"}},
        {"PALOP", "Online Publisher",
                {"KLT74D238G", "JW53MC843K", "L4DST38237", "JULIET0914", "PAUL121694", "ER96I2C784", "LU3D9A7H83",
                        "K7G5F3S6B9", "3S5F8CNM62", "DYNR27GAPD"}},
        {"PALPB", "PowerBase",
                {"8572YRT3DA", "AD37HCE662", "LG5F3PT28B", "SZ45Y7T9P2", "3T8J5F3S7K", "T4K37G5YAS", "T9M7C4B2A8",
                        "2R5HM87H3S", "T3R4J7S2M3", "7K5G8SL4A2"}},
        {"UTSNM", "Gas Nominations",
                {"G632T5N15G", "T542SR8F3K", "95R2KST347", "3KJ82R4685", "S4N56324C3", "T5L39DJ63S", "E87K424S31",
                        "GR5964D23R", "7325EJ5426", "632YG36RND"}}};
char decoded_activation[9];
ActivationRecord empty_record;
ActivationRecord *found_record;

/* 51a0 */
int check_activation(char *name, char *password)
{
    if ((found_record = find_activation(name, activation_records, 18)) != 0) {
        if (strnicmp(password, decode_activation(found_record, (unsigned char *)bturno), 8) == 0)
            return 1;
        return 0;
    }
    return 0;
}

/* 51f3 */
char *decode_activation(ActivationRecord *record, unsigned char *key)
{
    int digit;
    int row;
    int i;
    row = key[7] - '0';
    for (i = 0; i < 8; ++i) {
        digit = key[i] - '0';
        decoded_activation[i] = record->matrix[row][digit];
    }
    decoded_activation[8] = 0;
    return decoded_activation;
}

/* 5237 */
ActivationRecord *find_activation(char *name, ActivationRecord *records, int count)
{
    int order;
    ActivationRecord *low;
    ActivationRecord *middle;
    ActivationRecord *high;
    low = records;
    high = records + (count - 1);
    while (low <= high) {
        middle = low + (high - low) / 2;
        if ((order = strcmp(name, middle->name)) < 0) {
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
