/*************************************************************************************/
/*************************************************************************************/
/*     Dreamcastanropa: A hopeful demake of the that one game                        */
/*     Built by Dean Gollihugh                                                       */
/*     good luck everybody else                                                      */
/*************************************************************************************/

#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <dc/matrix.h>
#include <kos.h>
#include <kmg/kmg.h>
#include <dc/biosfont.h>

#include <arch/arch.h>

#include <dc/pvr.h>
#include <dc/pvr/pvr_txr.h>

#define REGISTRY_SIZE (sizeof(character_registry) / sizeof(CharacterMap))

KOS_INIT_FLAGS(INIT_DEFAULT);
bool dc_running = true;
extern uint8_t romdisk[];

float cam_x = 0.0f, cam_y = 400.0f, cam_z = -1300.0f; // ADJUST THIS AFTER IMAGE IMPLIMENTATION
float cam_rot = 0.0f;

// ======================================================================================================================================= //
// == Structs and tools for the junk drawer                                                                                             == //
// ======================================================================================================================================= //
typedef enum {
    STATE_TIME = 0,
    STATE_WAITUH = 5,
    STATE_WAIT_NO_SKIP = 6,
    STATE_SPAWN_POS = 8,
    STATE_TRIAL_TIMER = 11,
	STATE_SKILL_POINTS = 12,
	STATE_TRIAL_HEALTH = 13,
	STATE_MONOCOINS = 16,
	STATE_HANDBOOK_REGULATIONS = 17,
	STATE_CHAPTER_SCENE = 20,
	STATE_FIND_MONOCOIN = 30,
} Gamestate;

typedef enum  {
        UI_THOUGHT = 0,
        UI_TEXTBOX = 1,
        UI_NAME = 2,
        UI_HUD = 3,
        UI_MINIMAP = 5,
        UI_BG_BLACK = 6,
        UI_TEXTBOX_ONLY = 7,
        UI_CLASSTRIAL = 8,
        UI_BUSTUP = 9,
        UI_BG_MOVIE = 11,
        UI_SAVE = 12,
        UI_RUMBLE = 13,
        UI_CAM_PAN = 14,
        UI_CAM_LOOK = 15,
        UI_INVESTIGATE = 16,
        UI_CHOOSE_OPTION = 18,
        UI_CHOOSE_PRESENT = 19,
        UI_BLEEPTEXT = 23,
        UI_CAM_ZOOM = 25,
        UI_CAM_CHAR = 26,
        UI_CAM_SUBAREA = 27,
        UI_PANICTALKACTION = 33,
        UI_CHOOSE_EVIDENCE = 35,
        UI_CHOOSE_PERSON = 37,
        UI_MONOMONOMACHINE = 41,
        UI_VENDINGMACHINE = 44,
        UI_ISLANDMODE = 50,
        UI_MINIMAL = 51,
        UI_LOGICDIVE = 71,
        UI_SPLITSCREEN = 72,

        UI_TITLE = 73,
        UI_MAINMENU = 74,
        UI_DEBUG = 75,
        

    } UI_State;

typedef enum {
        BGM_OPENING,
        BGM_MENU_START,
        BGM_BEAUTIFUL_DEATH,
        BGM_WELCOME_TO_DESPAIR,
        BGM_BEAUTIFUL_MORNING,
		BGM_TO_SURVIVE,
		BGM_BOYS_LIFE_OF_DESPAIR,
		BGM_DESPAIR_SYNDROME_1,
		BGM_DESPAIR_SYNDROME_2,
		BGM_DEATH_WISH,
		BGM_DEATH_WISH_NO_INTRO,
		BGM_ALL_STAR_APOLOGIES,
		BGM_BEAUTIFUL_DAYS,
		BGM_100_MILE_JUNK_FOOD_DASH,
		BGM_NEW_WORLD_ORDER,
		BGM_MONOKUMA_AFTER_CLASS,
		BGM_BOX_15,
		BGM_BOX_16,
		BGM_DISTRUST,
		BGM_MONOKUMAS_LESSON,
		BGM_UNDERGROUND_TRIAL,
		BGM_CLASS_TRIAL_DAWN,
		BGM_CLASS_TRIAL_CHAOS,
		BGM_CLASS_TRIAL_THE_SUN,
		BGM_ARGUMENT_BREAK,
		BGM_ARGUMENT_TURN_UP_THE_HEAT,
		BGM_ARGUMENT_HOPE_VS_DESPAIR,
		BGM_HANGMANS_GAMBIT,
		BGM_CLOSING_ARGUMENT,
		BGM_CLIMATIC_REENACTMENT,
		BGM_BTB,
		BGM_SUPER_BTB,
		BGM_SUPER_FINAL_BTB,
		BGM_GOODBYE_DESPAIR_HIGH_SCHOOL,
		BGM_REBIRTH_REBUILD,
        BGM_RESET = 255
} DanganMusic;

typedef enum {
        ITEM_MINERAL_WATER,
        ITEM_COLA_COLA,
        ITEM_CIVET_COFFEE,
        ITEM_ROSE_HIP_TEA,
        ITEM_SEA_SALT,
        ITEM_POTATO_CHIPS,
        ITEM_PRISMATIC_HARDTACK,
        ITEM_BLACK_CROISSANT,
        ITEM_SONIC_CUP_A_NOODLE,
        ITEM_ROYAL_CURRY,
        ITEM_RATION,
        ITEM_FLOTATION_DONUT,
        ITEM_OVERFLOWING_LUNCH_BOX,
        ITEM_SUNFLOWER_SEEDS,
        ITEM_BIRDSEED,
        ITEM_KITTEN_HAIRCLIP,
        ITEM_EVERLASTING_BRACELET,
        ITEM_LOVE_STATUS_RING,
        ITEM_ZOLES_DIAMOND,
        ITEM_HOPES_PEAK_RING,
        ITEM_BLUEBERRY_PERFUME,
        ITEM_SCARAB_BROOCH,
        ITEM_GOD_OF_WAR_CHARM,
        ITEM_MACS_GLOVES,
        ITEM_GLASSES,
        ITEM_G_SICK,
        ITEM_ROLLER_SLIPPER,
        ITEM_RED_SCARF,
        ITEM_LEAF_COVERING,
        ITEM_TORNEKOS_PANTS,
        ITEM_BUNNY_EARMUFFS,
        ITEM_FRESH_BINDINGS,
        ITEM_JIMMY_DECAY_TSHIRT,
        ITEM_EMPERORS_THONG,
        ITEM_HAND_BRAY,
        ITEM_WATERLOVER,
        ITEM_DEMON_ANGEL_PRINESS_FIGURE,
        ITEM_ASTRAL_BOY_DOLL,
        ITEM_SHEERS,
        ITEM_LAYERING_SHEERS,
        ITEM_QUALITY_CHINCHILLA_COVER,
        ITEM_KIRLIN_CAMERA,
        ITEM_ADORABLE_REACTIONS_COLLECTION,
        ITEM_TUMBLEWEED,
        ITEM_UNENDING_DANDELION,
        ITEM_ROSE_IN_VITRO,
        ITEM_CHERRY_BLOSSOM_BOUQUET,
        ITEM_ROSE_WHIP,
        ITEM_ZANTESTUKEN,
        ITEM_MURAMASA,
        IETM_RAYGUN_ZURION,
        ITEM_GOLDEN_GUN,
        ITEM_BERSERKER_ARMOR,
        ITEM_SELF_DESTRUCTING_CASSETTE,
        ITEM_SILENT_RECEIVER,
        ITEM_PRETTY_HUNGRY_CATERPILLAR,
        ITEM_OLD_TIMEY_RADIO,
        ITEM_MR_FASTBALL,
        ITEM_ANTIQUE_DOLL,
        ITEM_CRYSTAL_SKULL,
        ITEM_GOLDEN_AIRPLANE,
        ITEM_PRINCIPLE_SHOTOKUS_GLOBE,
        ITEM_MOON_ROCK,
        ITEM_ASURA_TEARS,
        ITEM_SECRETS_OF_THE_OMOPLATA,
        ITEM_MILLENNIUM_PRIZE_PROBLEMS,
        ITEM_THE_FUNPLANE,
        ITEM_PROJECT_ZOMBIE,
        ITEM_PAGAN_DANCER,
        ITEM_TIPS_AND_TIPS,
        ITEM_MAIDENS_HANDBAG,
        ITEM_KOKESHI_DYNAMO,
        ITEM_THE_SECOND_BUTTON,
        ITEM_SOMEONES_GRADUATION_ALBUM,
        ITEM_VISE,
        ITEM_SACRED_TREE_SPRIG,
        ITEM_PUMICE,
        ITEM_OBLAAT,
        ITEM_WATER_FLUTE,
        ITEM_BOJOBO_DOLLS,
        ITEM_SMALL_LIGHT,
        ITEM_VOICE_CHANGING_BOWTIE,
        ITEM_ANCIENT_TOUR_TICKETS,
        ITEM_NOVELIST_FOUNTAIN_PEN,
        ITEM_IF_FAX,
        ITEM_CAT_DOG_MAGAZINE,
        ITEM_METEORITE_ARROWHEAD,
        ITEM_CHIN_DRILL,
        ITEM_GREEN_COSTUME,
        ITEM_RED_COSTUME,
        ITEM_A_MANS_FANTASY,
        ITEM_ESCAPE_BUTTON,
        ITEM_SCHOOL_CREST = 92,
        ITEM_DESPAIR_BAT = 93,
        ITEM_CRAZY_DIAMOND = 94,
        ITEM_SUPER_ROBO_JUSTICE = 95,
        ITEM_LUNAR_JUMP = 96,
        ITEM_DREAM_ISLAND_ROCKET = 97,
        ITEM_MONOKUMA_HAIRTIE = 98,
        ITEM_EASTER_EGG = 99
    } ItemList;

typedef enum {
        SKILL_INFLUENCE_ATTENTIVE = 0,
        SKILL_INFLUENCE_ENVIOUS = 1,
        SKILL_FOCUS_EXTRAORDINARY = 2,
        SKILL_FOCUS_MENACING = 3,
        SKILL_LOST_IN_THOUGHT = 4,
        SKILL_CHARISMA = 5,
        SKILL_COOL_COMPOSED = 6,
        SKILL_TRANQUILITY = 7,
        SKILL_DOWNSHIFT = 8,
        SKILL_UPSHIFT = 9,
        SKILL_ROBOT_JOCK = 10,
        SKILL_TRIGGER_HAPPY = 11,
        SKILL_CRYSTAL_PREDICTION = 12,
        SKILL_CHEAT_CODE = 13,
        SKILL_ALGORITHM = 14,
        SKILL_KINETIC_DEPTH = 15,
        SKILL_STEEL_PATIENCE = 16,
        SKILL_NEURAL_LIBERATION = 17,
        SKILL_DELUSION = 18,
        SKILL_BREATHING = 19,
        SKILL_MELODIOUS_VOICE = 20,
        SKILL_VOCABULARY = 21,
        SKILL_AMBIDEX = 22,
        SKILL_HANDIWORK = 23,
        SKILL_TRANCE = 24,
        SKILL_OBSERVATION = 25,
        SKILL_RUN = 26,
        SKILL_RAISE = 27,
        SKILL_HOPE = 40,
        SKILL_SP_MAX_PLUS1 = 41,
        SKILL_SP_MAX_PLUS2 = 42,
        SKILL_SP_MAX_PLUS3 = 43,
        SKILL_SP_MAX99 = 44
    } SkillList;


typedef struct
{
    uint32_t color;
    uint8_t char_id;
    uint8_t emotion_id;
    uint8_t pos_id;
    uint8_t active; // Is this character active? 1 = yes, 0 = no

    char name[32];
    float x, y, z;
    int width, height;
    float angle; //( 0 = UP, 90 = FLAT)
    float target_angle;
    float velocity;
    pvr_ptr_t texture;


} PopupCharacter;

PopupCharacter popup_characters[16]; // A bundle of 16 students

typedef struct
{
    uint8_t char_id;
    const char character_name[32];
    const char *vqv_path;
} CharacterMap;

CharacterMap character_registry[] = {
    {0x00, "MONOKUMA", "/rd/MONOKUMA.vq"},
    {0x01, "00_01", "/rd/00_01.vq"}
    // None of these guys exist //
};



typedef struct
{
    float x, y;
    float width, height;
    pvr_ptr_t txr;
} PopupBackground;

typedef struct 
{
    uint16_t label_id;
    uint32_t file_offset;
} ScriptLabel;


//Moved Gamestate up with other enums ^^

typedef struct
{
    Gamestate current_mode;
    UI_State current_menu;
    uint8_t *script_buffer;
    uint8_t flags[256][256];
    uint8_t obj_flag[256];
    uint8_t chr_flag[256];
    uint8_t option_flag[256];
    uint8_t last_flag_state; //0x27
    size_t script_size;
    size_t pc;

    uint16_t text_id;
    uint32_t text_section_offset;
    uint32_t script_start_offset;
    uint32_t opcode_base_offset;
    char current_speaker[32];
    char current_dialogue[2048];
    int window_visible;
    int script_finished;
    int waiting_for_input; // 1 = Press A to continue        // 1obv
    int label_count;
    ScriptLabel labels[256];
    

} DialogueManager; // gamestate for story time



// ======================================================================================================================================= //
// == 1byte and 2byte readers for .lin reading.                                                                                         == //
// ======================================================================================================================================= //

// unit8 reads 1 byte, uint16 reads 2 bytes. they help...
uint8_t read_byte(DialogueManager *dm)
{
    if (dm->pc >= dm->script_size) return 0;
    return dm->script_buffer[dm->pc++];
}

uint16_t readui16(DialogueManager *dm)
{
    if (dm->pc + 2 > dm->script_size) return 0;
    uint16_t val = (uint16_t)(dm->script_buffer[dm->pc] << 8 | dm->script_buffer[dm->pc + 1]);
    dm->pc += 2;    
    return val;
}

uint32 read32(DialogueManager *dm)
{
    if(dm->pc + 4 > dm->script_size) return 0;
    uint32_t val = (uint32_t)(dm->script_buffer[dm->pc] | (dm->script_buffer[dm->pc + 1] << 8) | (dm->script_buffer[dm->pc + 2] << 16) | (dm->script_buffer[dm->pc + 3] << 24));
    dm->pc += 4;
    return val;
}

// ======================================================================================================================================= //
// Sorry, I'm really lazy but the layout for this section is function                                                                   == //
//  -   get_dialogue                                                                                                                    == //
//  -   op_display_dialogue                                                                                                             == //
//  -   load_script
//  -   change_UI
//  -   draw & update "character"                                                                                                       == //
//  -   update script                                                                                                                   == //
// ======================================================================================================================================= //

void get_dialogue(DialogueManager *dm, uint16_t text_id); // lol

typedef void (*OpcodeFunction)(DialogueManager *dm, PopupCharacter *characters);
OpcodeFunction opcode_function[256]; // Array of function pointers for opcodes


void op_display_dialogue(DialogueManager *dm, PopupCharacter *characters)
{
    uint16_t text_id = readui16(dm);

    get_dialogue(dm, text_id);
    printf("Displaying Dialogue from Text ID %d: %s\n", text_id, dm->current_dialogue);
    printf("DEBUG: Current File POS: 0x%1x\n", dm->pc);
}

void op_load_script(DialogueManager *dm, PopupCharacter *characters){
    void pass_scan_scrpt(DialogueManager *dm);


    uint8_t arg_val1 = read_byte(dm);
    uint8_t arg_val2 = read_byte(dm);
    uint8_t arg_val3 = read_byte(dm);

    char filename[64];
    snprintf(filename, sizeof(filename), "/rd/e%02d_%03d_%03d.lin", arg_val1, arg_val2, arg_val3);

    FILE *f = fopen(filename, "rb");
    if(!f){
        printf("Didn't find %s, Gonna Throw up: BLREHHEEJHDHEYHOI\n", filename);
        dm->pc = dm->script_start_offset;
        dm->waiting_for_input = 0;
        return;
    } 
    else { 
            printf("Op_Load_Script: %s has been found will be set up.\n", filename);

            uint8_t opcode = dm->script_buffer[dm->pc++];

        if (opcode == 0x70){
            if (dm->pc >= dm->script_size) return;
            opcode = dm->script_buffer[dm->pc++];
        }
            if (opcode == 0x1A){
            printf("STOP SCRIPT!! Transitioning to next file instead of dipping thx.\n");
            fseek(f, 0, SEEK_END);
                dm->script_size = ftell(f);
                fseek(f, 0, SEEK_SET);

                dm->script_buffer = (uint8_t *)malloc(dm->script_size);
                if (dm->script_buffer == NULL){
                printf("ERROR: Failed to allocate %zu bytes for buffer!!\n", dm->script_size);
                fclose(f);
                return;
            }
            fread(dm->script_buffer, 1, dm->script_size, f);
            fclose(f);
            dm->pc = 0;
            uint32_t script_type = read32(dm);
            dm->script_start_offset = read32(dm);

            if (script_type == 0){
            uint32_t file_size = read32(dm);
            dm->text_section_offset = file_size;
            printf("Loaded Textless file... Header Size: 0x%X\n", (unsigned int)dm->script_start_offset);
        }
    else if (script_type == 1){
        dm->text_section_offset = read32(dm);
        uint32_t file_size = read32(dm);
        printf("Loaded Headless Text Script... Start: 0x%X at Text Section 0x%X\n", (unsigned int)dm->script_start_offset, (unsigned int)dm->text_section_offset);
    }
    else if (script_type == 2){
                dm->text_section_offset = read32(dm);
        printf("Loaded Text Script (Horay!)... Start: 0x%X at Text Section 0x%X\n", (unsigned int)dm->script_start_offset, (unsigned int)dm->text_section_offset);
    }
    else
    {
        printf("ERROR! Unknown Script Type?? %ld\n", script_type);
        return;
    }
} else {dm->script_buffer[dm->pc++];}
    
    pass_scan_scrpt(dm);
            dm->pc = dm->script_start_offset;
            dm->waiting_for_input = 0;

    }
}


void op_restart_script(DialogueManager *dm, PopupCharacter *characters){
        printf("[0x1C]: Restart Script");
        dm->pc = dm->script_start_offset;
        dm->waiting_for_input = 0;
}

void op_Sprite(DialogueManager *dm, PopupCharacter *chaqracters){
    uint8_t slot        = read_byte(dm);
    uint8_t char_id     = read_byte(dm);
    uint8_t emotion_id  = read_byte(dm);
    uint8_t sprite_code = read_byte(dm);
    uint8_t cam_code    = read_byte(dm);

    
}

void op_change_ui(DialogueManager *dm, PopupCharacter *characters){
    uint8_t element = read_byte(dm);
    uint8_t state   = read_byte(dm);

    printf("ChangeUI: 0x%02X --> State: %d\n", element, state);

}

void op_set_flag(DialogueManager *dm, PopupCharacter *characters){
    uint8_t group       = read_byte(dm);
    uint8_t flag_id     = read_byte(dm);
    uint8_t flag_state  = read_byte(dm);

    dm->flags[group][flag_id] = flag_state;
    dm->last_flag_state = flag_state;
    printf("Set Flag G:0x%02X ID: 0x%02X --> State: 0x%d \n", group, flag_id, flag_state);


}

void op_check_character(DialogueManager *dm, PopupCharacter *characters){
    uint8_t char_id = read_byte(dm);
    dm->last_flag_state = (dm->chr_flag[char_id] != 0) ? 1 : 0;
    printf("Check Character ID: 0x%02X --> Result: %d\n", char_id, dm->last_flag_state);
}

void op_check_object(DialogueManager *dm, PopupCharacter *characters){
    uint8_t object_id = read_byte(dm);
    dm->last_flag_state = (dm->obj_flag[object_id] != 0) ? 1 : 0;
    printf("Check Object ID: 0x%02X --> Result: %d\n", object_id, dm->last_flag_state);
}

void op_check_label(DialogueManager *dm, PopupCharacter *characters){
    uint8_t group        = read_byte(dm);
    uint8_t target_label = read_byte(dm);
    printf("Label Marker G:%d ID: %d at POS: 0x%lX\n", group, target_label, (unsigned long)dm->pc);
}

void op_set_option(DialogueManager *dm, PopupCharacter *characters){
    uint8_t option_id = read_byte(dm);
    dm->last_flag_state = dm->option_flag[option_id];
    printf("Set Option ID: 0x%02X --> Result: %d\n", option_id, dm->last_flag_state);
}

void op_goto_label(DialogueManager *dm, PopupCharacter *characters){
    uint8_t group        = read_byte(dm);
    uint8_t target_label = read_byte(dm);

    for(int i = 0; i < dm->label_count; i++){
        if(dm->labels[i].label_id == target_label){
            dm->pc = dm->labels[i].file_offset;
            printf("Unconditonal Jump to label %d --> New POS: 0x%lx ---\n", target_label, (unsigned long)dm->pc);
            return;
        }
    }
    printf("ERROR: goto label %d was not found!!\n", target_label);
}

void op_cond_jump_label(DialogueManager *dm, PopupCharacter *characters){
    uint8_t group           = read_byte(dm);
    uint8_t flag_id         = read_byte(dm);
    uint8_t expected_state  = read_byte(dm);
    uint8_t target_label    = read_byte(dm);
    printf("CheckFlagA: G: 0x%02X ID: 0x%02X --> %d (Current: %d)...", group, flag_id, expected_state, dm->flags[group][flag_id]);
    if (dm->flags[group][flag_id] == expected_state){
        for(int i = 0; i < dm->label_count; i++){
            if(dm->labels[i].label_id == target_label){
                dm->pc = dm->labels[i].file_offset;
                printf("  --> Condition Met! Jumping to Label %d (POS: 0x%lX)\n", target_label, (unsigned long)dm->pc);
                return;
            }
        }
        printf("ERROR: Target Label %d not found!!\n", target_label);
    }
    else{
        printf("  --> Condition False! Continue with execution... \n");
    }
}

void op_CheckFlagB(DialogueManager *dm, PopupCharacter *characters){
    uint8_t group           = read_byte(dm);
    uint8_t flag_id         = read_byte(dm);
    uint8_t expected_state  = read_byte(dm);
    uint16_t target_label   = readui16(dm);
    printf("CheckFlagB: G: 0x%02X ID: 0x%02X --> %d (Current: %d)...", group, flag_id, expected_state, dm->flags[group][flag_id]);
    if(dm->flags[group][flag_id] == expected_state){
        for(int i = 0; i < dm->label_count; i++){
            if(dm->labels[i].label_id == target_label){
                dm->pc = dm->labels[i].file_offset;
                printf("  --> Condition Met! Jumping to Label %d (POS: 0x%lX)\n", target_label, (unsigned long)dm->pc);
                return;
            }
        }
        printf("ERROR: Target Label %d not found!!\n", target_label);
    }
    else{
        printf("  --> Condition False! Continue with execution... \n");
    }
}


int opcode_args[256] = {0};
void init_opcode_table()
{

    // yeah this gets nuked later

    opcode_args[0x00] = 2;
    opcode_args[0x01] = 3; // load sprite
    opcode_args[0x02] = 2; // Text
    opcode_args[0x03] = 1; // TextBox Format
    opcode_args[0x04] = 4; // Post Processing Filter
    opcode_args[0x05] = 2; // Movie
    opcode_args[0x06] = 8; // Animation
    opcode_args[0x08] = 5; // Voice
    opcode_args[0x09] = 3; // Music
    opcode_args[0x0A] = 3; // SoundA
    opcode_args[0x0B] = 2; // SoundB
    opcode_args[0x0C] = 2; // AddTruthBullets
    opcode_args[0x0D] = 3; // AddPresents
    opcode_args[0x0E] = 2;
    opcode_args[0x0F] = 3;
    opcode_args[0x10] = 3;
    opcode_args[0x11] = 4;
    opcode_args[0x14] = 3;  // "Trial camera"
    opcode_args[0x15] = 3;  // Load Map
    opcode_args[0x19] = 3;  // Load Script (handled separately since it changes the file being read)
    opcode_args[0x1A] = 0;  // End Script (just stop reading, no args)
    opcode_args[0x1B] = 3;  // Run Script (handled separately since it changes the flow of execution)
    opcode_args[0x1C] = 0;  // Restart Script
    opcode_args[0x1E] = 5;  // Sprite
    opcode_args[0x1F] = 7;  // ScreenFlash
    opcode_args[0x20] = 5;  // SpriteFlash
    opcode_args[0x21] = 1;  // Speaker
    opcode_args[0x22] = 3;  // ScreenFade
    opcode_args[0x23] = 5;  // Object state
    opcode_args[0x25] = 2;  // ChangeUI
    opcode_args[0x26] = 3;
    opcode_args[0x27] = 1;
    opcode_args[0x29] = 1;
    opcode_args[0x2A] = 2;  //
    opcode_args[0x2B] = 1;  //Set Option

    opcode_args[0x2D] = 0;  // camera flash?
    opcode_args[0x2E] = 2;  // Camera chake
    opcode_args[0x2F] = 10; // NULL
    opcode_args[0x30] = 3;  // Showbackground
    opcode_args[0x32] = 1;  // truyh bullets
    opcode_args[0x33] = 4;  // SetGameState
    opcode_args[0x34] = 2;
    opcode_args[0x35] = 4; 
    opcode_args[0x36] = 5;
    opcode_args[0x38] = 5; // CheckRelationA
    opcode_args[0x39] = 5; // CheckRelationB
    opcode_args[0x3A] = 0; // wait for input (handled separately since it changes the flow of execution)
    opcode_args[0x3B] = 0; // wait frame 
    opcode_args[0x3C] = 0; // If_flagCheck




    // ======================================================================================================================================= //
    // == Opcodes to functions                                                                                                              == //
    // ======================================================================================================================================= //

    
    opcode_function[0x02] = op_display_dialogue;
    opcode_function[0x19] = op_load_script;
    opcode_function[0x1C] = op_restart_script;
    opcode_function[0x26] = op_set_flag;
    opcode_function[0x27] = op_check_character;
    opcode_function[0x29] = op_check_object;
    opcode_function[0x2A] = op_check_label;
    opcode_function[0x2B] = op_set_option;
    opcode_function[0x34] = op_goto_label;
    opcode_function[0x35] = op_cond_jump_label;
    opcode_function[0x36] = op_CheckFlagB;
}

void pass_scan_scrpt(DialogueManager *dm){
    size_t scan_pc = dm->script_start_offset;
    dm->label_count = 0;
    printf("\n--- Starting First Read... \n");
    while(scan_pc < dm->script_size){
        uint8_t opcode = dm->script_buffer[scan_pc++];
        if(opcode == 0x70){
            if(scan_pc >= dm->script_size) break;
            opcode = dm->script_buffer[scan_pc++];
        }
        if(opcode == 0x1A)break;
        if(opcode == 0x2A){
            if(scan_pc + 2 >  dm->script_size) break;
            uint8_t group   = dm->script_buffer[scan_pc++];
            uint8_t label_id = dm->script_buffer[scan_pc++];
            
            
            if(dm->label_count < 256){
                dm->labels[dm->label_count].label_id = label_id;
                dm->labels[dm->label_count].file_offset = scan_pc;
                printf("First Read Label G:%d ID: %d --> Offset 0x%lX\n", group, label_id, (unsigned long)scan_pc);
                dm->label_count++;
            }

        }
        else{scan_pc += opcode_args[opcode];}
    }
    printf("Scan complete: Indexed %d Labels ---\n", dm->label_count);
}

pvr_ptr_t load_vqv(const char *filename, int *width, int *height)
{
    FILE *f = fopen(filename, "rb");

    if (!f)
    {
        printf("[LOAD_VQV] Failed to open VQV file: %s\n", filename);
        return NULL;
    }
    fseek(f, 0, SEEK_END);
    size_t size = ftell(f);
    fseek(f, 0, SEEK_SET);

    pvr_ptr_t txr = pvr_mem_malloc(size);
    fread(txr, 1, size, f);
    fclose(f);

    *width = 1024;
    *height = 1024;

    return txr;
}

void get_dialogue(DialogueManager *dm, uint16_t text_id)
{
    uint32_t pointer_loc = dm->text_section_offset + (text_id * 4);
    if (pointer_loc + 4 > dm->script_size){
        strcpy(dm->current_dialogue, "[OUT OF BOUNDS]");
        return;
    }

    uint32_t string_offset = dm->script_buffer[pointer_loc] | (dm->script_buffer[pointer_loc + 1] << 8) | (dm->script_buffer[pointer_loc + 2] << 16) | (dm->script_buffer[pointer_loc + 3] << 24);


    uint32_t target_address = dm->text_section_offset + string_offset;
    if (target_address >= dm->script_size){
        strcpy(dm->current_dialogue, "[STRING OOB]");
        return;
    }
    int i = 0;
    uint32_t curr = target_address;
    while (i < 2047 && curr < dm->script_size){
        uint8_t c = dm->script_buffer[curr++];
        if (c == 0){
            if(curr >= dm->script_size || dm->script_buffer[curr] == 0){
                break;
            }
            continue;
        }
        dm->current_dialogue[i++] = (char)c;
    }
    dm->current_dialogue[i] = '\0';
}

void draw_textbox_bg()
{
    pvr_poly_cxt_t cxt;
    pvr_poly_hdr_t hdr;
    pvr_vertex_t vert;
    pvr_poly_cxt_txr(&cxt, PVR_LIST_TR_POLY, PVR_TXRFMT_ARGB4444 | PVR_TXRFMT_VQ_ENABLE | PVR_TXRFMT_TWIDDLED, 512, 256, ((uint8_t *)popup_characters[0].texture), PVR_FILTER_BILINEAR);
    pvr_poly_compile(&hdr, &cxt);
    pvr_prim(&hdr, sizeof(hdr));

    // Draw a simple rectangle as the textbox background
    vert.flags = PVR_CMD_VERTEX;
    vert.x = 50;
    vert.y = 350;
    vert.z = 5.0f;
    vert.u = 0.0f;
    vert.v = 0.0f;
    vert.argb = PVR_PACK_COLOR(1.0f, 1.0f, 1.0f, 1.0f);
    pvr_prim(&vert, sizeof(vert));

    vert.x = 562; // 50 + width of 512
    vert.y = 350;
    vert.u = 1.0f;
    vert.v = 0.0f;
    pvr_prim(&vert, sizeof(vert));

    vert.x = 50;
    vert.y = 606; // 350 + height of 256
    vert.u = 0.0f;
    vert.v = 1.0f;
    pvr_prim(&vert, sizeof(vert));

    vert.flags = PVR_CMD_VERTEX_EOL;

    vert.x = 562;
    vert.y = 606;
    vert.u = 1.0f;
    vert.v = 1.0f;
    pvr_prim(&vert, sizeof(vert));
}

// ======================================================================================================================================= //
// == draw_text is a Placeholder and is broken and gone                                                                                          == //
// ======================================================================================================================================= //



void update_script(DialogueManager *dm, PopupCharacter popup_characters[])
{

    while (!dm->script_finished && !dm->waiting_for_input)
    {
        uint32_t current_pos = dm->pc;
        if (dm->pc >= dm->script_size){
            dm->script_finished = 1;
            printf("End Of File!!!\n");
            break;
        }
        uint8_t opcode = dm->script_buffer[dm->pc++];

        if (opcode == 0x70){
            if (dm->pc >= dm->script_size) break;
            opcode = dm->script_buffer[dm->pc++];
        }
            if (opcode == 0x1A){
            dm->script_finished = 1;
            dm->window_visible = 0;
            printf("End Script Command, Goodbye lol\n");
            break;
        }
            if (opcode == 0x3A){
            dm->waiting_for_input = 1;
            break;
        }
            if (opcode_function[opcode] != NULL){
                opcode_function[opcode](dm, popup_characters);
        }
            else {
                int args_to_skip = opcode_args[opcode];
                printf("Unknown Opcode: 0x%02X,at POS 0x%lX (skipped %d bytes) Consult Opcode_function[opcode] Idiot...\n", opcode, current_pos, args_to_skip);
                dm->pc += args_to_skip;
                if (args_to_skip == 0 && opcode == 0){
                printf(" (args_to_skip == 0 && opcode == 0) AAAH AHHH LOOK AT ME\n");
                break;
                }
        }
    }
}

// ======================================================================================================================================= //
// == This makes the character actually POP...                                                                                          == //
// ======================================================================================================================================= //

void update_popup_character(PopupCharacter *character)
{

    float damp_force = 0.90f;

    if (character->active)
    {
        float force = (character->target_angle - character->angle) * 0.15; // Spring force

        if (character->target_angle > 0.1f)
        {
            damp_force = 0.50f;
        }

        character->velocity = (character->velocity + force) * damp_force; // Damping
        character->angle += character->velocity;

        if (fabs(character->velocity) < 0.05 && fabs(force) < 0.05)
        {
            character->angle = character->target_angle; // Snap to target
            character->velocity = 0;
        }
    }
}

void draw_popup_character(PopupCharacter *c)
{
    pvr_poly_cxt_t cxt;
    pvr_poly_hdr_t hdr;
    pvr_vertex_t vert;

    mat_identity();
    mat_perspective(320.0f, 240.0f, 1.0f, 1.0f, 1000.0f);

    mat_translate(cam_x, cam_y, cam_z);
    mat_rotate_y(cam_rot * (M_PI / 180.0f));

    mat_translate(c->x, c->y, c->z);
    mat_rotate_x(c->angle * (M_PI / 180.0f));

    pvr_poly_cxt_txr(&cxt, PVR_LIST_TR_POLY, PVR_TXRFMT_ARGB1555 | PVR_TXRFMT_VQ_ENABLE | PVR_TXRFMT_TWIDDLED, c->width, c->height, ((uint8_t *)c->texture), PVR_FILTER_BILINEAR);
    pvr_poly_compile(&hdr, &cxt);
    pvr_prim(&hdr, sizeof(hdr));

    /***************************** BROKEN BROKEN BROKEN BROKEN BROKEN BROKEN BROKEN BROKEN BROKEN BROKEN BROKEN BROKEN *****************************/

    float w2 = c->width / 2.0f;
    float h = c->height;

    float points[4][3] = {
        {-w2, -h, 0.0f}, {w2, -h, 0.0f}, {-w2, 0.0f}, {w2, 0.0f}};
    float u[4] = {0.0f, 1.0f, 0.0f, 1.0f};
    float v[4] = {0.0f, 0.0f, 1.0f, 1.0f};

    for (int i = 0; i < 4; i++)
    {
        float tx = points[i][0];
        float ty = points[i][1];
        float tz = points[i][2];

        mat_trans_single(tx, ty, tz);

        vert.flags = (i == 3) ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX;
        vert.x = tx;
        vert.y = ty;
        vert.z = tz;
        vert.u = u[i];
        vert.v = v[i];
        vert.argb = PVR_PACK_COLOR(1.0f, 1.0f, 1.0f, 1.0f);
        vert.oargb = 0.0f;
        pvr_prim(&vert, sizeof(vert));
    }
    /***************************** BROKEN BROKEN BROKEN BROKEN BROKEN BROKEN BROKEN BROKEN BROKEN BROKEN BROKEN BROKEN *****************************/
}

void cycle_popup_texture(PopupCharacter *c){
    static int current_index = 0;
    current_index = (current_index + 1) % REGISTRY_SIZE;

    if(c->texture != NULL){
        pvr_mem_free(c->texture);
        c->texture = NULL;
    }
    int w, h;
    c->texture = load_vqv(character_registry[current_index].vqv_path, &w, &h);
    c->width = w;
    c->height = h;
    strcpy(c->name, character_registry[current_index].vqv_path);

}


// ======================================================================================================================================= //
// == The One Big Main File                                                                                                             == //
// ======================================================================================================================================= //

int main(int argc, char *argv[])
{

    pvr_init_defaults();
    pvr_set_bg_color(0.0f, 0.0f, 0.0f);
    fs_romdisk_mount("/rd", romdisk, 0); // Mount the romdisk containing assets

    printf("Initializing opcode table...\n");
    init_opcode_table();

    DialogueManager *dm =
        (DialogueManager *)malloc(sizeof(DialogueManager));
    if (dm == NULL)
    {
        printf("Failed to allocate memory for DialogueManager.\n");
        return -1;
    }
    memset(dm, 0, sizeof(DialogueManager));

    FILE *f = fopen("/rd/e00_002_000.lin", "rb");
    if(!f){
        printf("Error: Failed to open file.\n");
        return -1;
    }

    fseek(f, 0, SEEK_END);
    dm->script_size = ftell(f);
    fseek(f, 0, SEEK_SET);

    dm->script_buffer = (uint8_t *)malloc(dm->script_size);
    if (dm->script_buffer == NULL){
        printf("ERROR: Failed to allocate %zu bytes for buffer!!\n", dm->script_size);
        fclose(f);
        return -1;
    }
    fread(dm->script_buffer, 1, dm->script_size, f);
    fclose(f);

    dm->pc = 0;
    uint32_t script_type = read32(dm);
    dm->script_start_offset = read32(dm);

    if (script_type == 0){
        uint32_t file_size = read32(dm);
        dm->text_section_offset = file_size;
        printf("Loaded Textless file... Header Size: 0x%X\n", (unsigned int)dm->script_start_offset);
    }
    else if (script_type == 1){
        dm->text_section_offset = read32(dm);
        uint32_t file_size = read32(dm);
        printf("Loaded Headless Text Script... Start: 0x%X at Text Section 0x%X\n", (unsigned int)dm->script_start_offset, (unsigned int)dm->text_section_offset);
    }
    else if (script_type == 2){
                dm->text_section_offset = read32(dm);
        printf("Loaded Text Script (Horay!)... Start: 0x%X at Text Section 0x%X\n", (unsigned int)dm->script_start_offset, (unsigned int)dm->text_section_offset);
    }
    else
    {
        printf("ERROR! Unknown Script Type?? %ld\n", script_type);
        return -1;
    }
    
    pass_scan_scrpt(dm);
    dm->pc = dm->script_start_offset;

    dm->waiting_for_input = 0;
    dm->window_visible = 0;
    dm->script_finished = 0;

    strcpy(dm->current_speaker, "MONOK0000MA");
    strcpy(dm->current_dialogue, ""); // Placeholder dialogue

    printf("Initializing Monokuma...\n");

    int w, h;
    strcpy(popup_characters[0].name, "MONOKUMA");
    popup_characters[0].texture = load_vqv("/rd/MONOKUMA.vq", &w, &h);

    popup_characters[0].width = 1024.0f; // (float)w previously idk
    popup_characters[0].height = 1024.0f;
    popup_characters[0].x = 0.f;
    popup_characters[0].y = 0.f;
    popup_characters[0].z = 5.0f;
    popup_characters[0].angle = 90.0f;
    popup_characters[0].active = 1;

    if (popup_characters[0].texture != NULL)
    {
        static int once = 0;
        if (!once)
        {
            printf("Monokuma texture loaded successfully! at %p\n", popup_characters[0].texture);
            once = 1;
        }
    }

    maple_device_t *cont;
    cont_state_t *state;
    uint32_t last_buttons = 0;

    // Loop
    while (dc_running)
    {
        cont = maple_enum_type(0, MAPLE_FUNC_CONTROLLER);

        if (cont)
        {
            state = (cont_state_t *)maple_dev_status(cont);
            // camera
            if (state->buttons & CONT_DPAD_UP)
                cam_z += 5.0f;
            if (state->buttons & CONT_DPAD_DOWN)
                cam_z -= 5.0f;
            if (state->buttons & CONT_DPAD_LEFT)
                cam_rot -= 5.0f;
            if (state->buttons & CONT_DPAD_RIGHT)
                cam_rot += 5.0f;

            if (state->buttons & CONT_B)
            {
                popup_characters[0].target_angle = 90.0f;
            }
            else
            {
                popup_characters[0].target_angle = 0.0f;
            }

            if ((state->buttons & CONT_A) && !(last_buttons & CONT_A))
            {
                if (dm->waiting_for_input)
                {
                    dm->waiting_for_input = 0;
                }
            }
            if(state->buttons & CONT_X){
                if(!(last_buttons & CONT_X)){
                    cycle_popup_texture(&popup_characters[0]);
                }
            }
            last_buttons = state->buttons;
        }

        update_script(dm, popup_characters);
        for (int i = 0; i < 16; i++)
        {
            update_popup_character(&popup_characters[i]);
            if (dm->window_visible)
            {
                // If the dialogue window is visible, we could also update its position/animation here

            
            }
        }

    // ==================== //
    // == PVR            == //
    // ==================== //

        pvr_wait_ready();
        pvr_scene_begin();

        pvr_list_begin(PVR_LIST_OP_POLY);
        pvr_list_finish();

        pvr_list_begin(PVR_LIST_TR_POLY);
        for (int i = 0; i < 16; i++)
        {
            if (popup_characters[i].active)
            {
                draw_popup_character(&popup_characters[i]);
            }
        }

        pvr_list_finish();
        pvr_scene_finish();
    }

    return 0;
}
