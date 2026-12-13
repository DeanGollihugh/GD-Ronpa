/*************************************************************************************/
/*************************************************************************************/
/*     GD-Ronpa: Lin file Adaptation Layer for Dreamcast                            */
/*     Built by Dean Gollihugh                                                       */
/*     good luck everybody else                                    V0.1              */
/*************************************************************************************/



#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <dc/matrix.h>
#include <kos.h>
#include <dc/fs_iso9660.h>
#include <kmg/kmg.h>
#include <dc/biosfont.h>

#include <arch/arch.h>

#include <dc/pvr.h>
#include <dc/pvr/pvr_txr.h>

#define REGISTRY_SIZE (sizeof(character_registry) / sizeof(CharacterMap))
#define MAX_UI_ELEMENTS 64
#define TEXTBOX_X 50.0f
#define TEXTBOX_Y 350.0f
#define TEXTBOX_W 540.0f
#define TEXTBOX_H 110.0f
#define NAMEPLATE_H 30.0f
#define NAMEPLATE_GAP 2.0f


KOS_INIT_FLAGS(INIT_DEFAULT);
bool dc_running = true;
extern uint8_t romdisk[];



float cam_x = 0.0f, cam_y = 0.0f, cam_z = 0.0f; // ADJUST THIS AFTER IMAGE IMPLIMENTATION
float cam_rot = 0.0f;

pvr_ptr_t font_tex = NULL;
int font_tex_w = 128;
int font_tex_h = 128;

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

typedef enum {
        SPRITE_3D,
        SPRITE_SHOW,
        SPRITE_SHOW_DELAY,
        SPRITE_HIDE,
        SPRITE_HIDE_2,
        SPRITE_HIDE_FADE_RIGHT,
        SPRITE_LEAVE = 7
}spritecode;

typedef struct {
    uint8_t char_id;
    const char character_name[32];
    
} CharacterMap;

typedef struct
{
    
    uint32_t color;
    uint8_t char_id;
    uint8_t emotion_id;
    uint8_t active; // Is this character active? 1 = yes, 0 = no

    char name[32];
    float x, y, z;
    int width, height;
    float angle; //( 0 = UP, 90 = FLAT)
    float target_angle;
    float velocity;
    pvr_ptr_t texture;
    CharacterMap character_registry[];

} PopupCharacter;

PopupCharacter popup_characters[16]; // A bundle of 16 students



CharacterMap character_registry[] = {
    {0x00, "MAKOTO"},
    {0x01, "KIYOTAKA"},
    {0x02, "BYAKUYA"},
    {0x03, "MONDO"},
    {0x04, "LEON"},
    {0x05, "HIFUMI"},
    {0x06, "YASUHIRO"},
    {0x07, "MAIZONO"},
    {0x08, "KIRIGIRI"},
    {0x09, "ASAHINA"},
    {0x0A, "TOUKO"},
    {0x0B, "OGAMI"},
    {0x0C, "CELES"},
    {0x0D, "JUNKO"},
    {0x0E, "CHIHIRO"},
    {0x0F, "MONOKUMA"},
    {0x10, "JUNKO_ENOSHIMA"},
    {0x11, "ALTEREGO"},
    {0x12, "GENOCIDER"},
    {0x13, "HEADMASTER"},
    {0x14, "MAKOTO_MOM"},
    {0x15, "MAKOTO_DAD"},
    {0x16, "MAKOTO_SISTER"},
    {0x17, "KIYOTAKA_MONDO"},
    {0x18, "DAIYA"},
    {0x19, "NARRATOR"},
    {0x1B, "DEBATE"},
    {0x1E, "UNKNOWN"},
    {0x1F, "SYSTEM"},
};



typedef struct {
    int target_action_id;
    int id;
    int focused_id;
    bool active;
    bool clickable;
    float x, y;
    float width, height;
    pvr_ptr_t txr;
} UI_Element;

typedef struct {
    UI_Element elements[MAX_UI_ELEMENTS];
    int focused_id;
} UI_Context;

UI_Context ui_ctx;

typedef struct 
{
    uint16_t label_id;
    uint32_t file_offset;
} ScriptLabel;

typedef struct 
{
    uint16_t object_id;
    uint32_t file_offset;
} ObjectLabel;

typedef struct 
{
    uint16_t char_id;
    uint32_t file_offset;
} CharacterLabel;

//Moved Gamestate up with other enums ^^

typedef struct
{
    Gamestate current_mode;
    UI_State current_menu[128];
    DanganMusic current_piece[256];
    ScriptLabel labels[256];
    ObjectLabel objects[256];
    CharacterLabel Chr[64];
    uint8_t *script_buffer;
    uint8_t flags[256];
    uint8_t obj_flag[256];
    uint8_t chr_flag[256];
    uint8_t option_flag[256];
    uint8_t last_flag_state; //0x27
    size_t script_size;
    size_t pc;

    uint16_t text_id;
    uint32_t return_pc;
    uint32_t text_section_offset;
    uint32_t script_start_offset;
    uint32_t opcode_base_offset;
    char current_speaker[32];
    char current_dialogue[2048];
    
    
    int script_finished;
    int wait_frames;
    int waiting_for_input; // 1 = Press A to continue        // 1obv
    int label_count;
    int state_variable[64];
    int selected_choice;
    int choice_count;
    struct {
        char text[64];
        uint16_t target_label;
    }active_choices[8];
} DialogueManager; // gamestate for story time

typedef struct {
    void (*on_set)(UI_Context *ctx, DialogueManager *dm, int state_val);
    void (*on_render)(UI_Context *ctx, DialogueManager *dm);
    void (*on_input)(UI_Context *ctx, DialogueManager *dm, const cont_state_t *pad, uint32_t pressed, PopupCharacter *characters);
} UI_Handler;

void get_dialogue(DialogueManager *dm, uint16_t text_id); // lol
void update_script(DialogueManager *dm, PopupCharacter popup_characters[]);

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

uint32_t read32(DialogueManager *dm)
{
    if(dm->pc + 4 > dm->script_size) return 0;
    uint32_t val = (uint32_t)(dm->script_buffer[dm->pc] | (dm->script_buffer[dm->pc + 1] << 8) | (dm->script_buffer[dm->pc + 2] << 16) | (dm->script_buffer[dm->pc + 3] << 24));
    dm->pc += 4;
    return val;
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

/*
    *width = 1024;
    *height = 1024;
*/
    return txr;
}


void draw_text(const char *text, float start_x, float start_y, float scale, uint32_t color){
    if(!text)return;
    pvr_poly_cxt_t cxt;
    pvr_poly_hdr_t hdr;
    pvr_vertex_t vert;

    pvr_poly_cxt_txr(&cxt, PVR_LIST_TR_POLY, PVR_TXRFMT_ARGB4444 | PVR_TXRFMT_VQ_ENABLE | PVR_TXRFMT_TWIDDLED, font_tex_w, font_tex_h, font_tex, PVR_FILTER_NONE);
    pvr_poly_compile(&hdr, &cxt);
    pvr_prim(&hdr, sizeof(hdr));

    float char_w = 8.0f * scale;
    float char_h = 12.0f * scale;
    float curr_x = start_x;
    float curr_y = start_y;

    float max_width = 480.0f;
    float newlinespace = 4.0f;

    for(int i = 0; text[i] != '\0'; i++){
        char c = text[i];
        if (c == '\n'){
            curr_x = start_x;
            curr_y += char_h + newlinespace;
            continue;
        }
        if((curr_x - start_x + char_w) > max_width){
            curr_x = start_x;
            curr_y += char_h + newlinespace;

        }

    if (c < 32 || c > 126) c = '?';
    int idx = c -32;
    int grid_x = idx % 16;
    int grid_y = idx / 16;

    float px_left = grid_x * 8.0f;
    float px_top = grid_y * 12.0f;

    float u0 = px_left / (float)font_tex_w;
    float v0 = px_top / (float)font_tex_h;
    float u1 = (px_left + 8.0f) / (float)font_tex_w;
    float v1 = (px_top + 12.0f) / (float)font_tex_h;

    vert.flags = PVR_CMD_VERTEX;
    vert.x = curr_x;
    vert.y = curr_y;
    vert.z = 15.0f;
    vert.u = u0;
    vert.v = v0;
    vert.argb = color;
    vert.oargb = 0.0f;
    pvr_prim(&vert, sizeof(vert));

    vert.x = curr_x + char_w;
    vert.y = curr_y;
    vert.z = 10.0f;
    vert.u = u1;
    vert.v = v0;
    pvr_prim(&vert, sizeof(vert));

    vert.x = curr_x;
    vert.y = curr_y + char_h;
    vert.z = 10.0f;
    vert.u = u0;
    vert.v = v1;
    pvr_prim(&vert, sizeof(vert));

    vert.flags = PVR_CMD_VERTEX_EOL;
    vert.x = curr_x + char_w;
    vert.y = curr_y + char_h;
    vert.z = 10.0f;
    vert.u = u1;
    vert.v = v1;
    pvr_prim(&vert, sizeof(vert));

    curr_x += char_w - (1.0f * scale);
    }

}





void execute_generic_animation(){

}


void sprite_code_act(PopupCharacter *characters, int slot, uint8_t sprite_opcode){
   
    switch ((spritecode)sprite_opcode){
        case SPRITE_SHOW_DELAY: 
        case SPRITE_3D: /* Biggest Prank ever */
        case SPRITE_SHOW:
        characters[slot].active = 1;
        characters[slot].target_angle = 0.0f;
        break;

        case SPRITE_HIDE:
        case SPRITE_HIDE_2:
        case SPRITE_HIDE_FADE_RIGHT:
        case SPRITE_LEAVE:
        characters[slot].active = 0; 
        characters[slot].target_angle = 90.0f;
        break;
    
    }

}

void camera_opcode_act(PopupCharacter *characters, int slot){
    if(!characters[slot].active) return;
    cam_x = -characters[slot].x;
    cam_y = -characters[slot].y;
    cam_z = -characters[slot].z - 255.0f;

}




// ======================================================================================================================================= //

void set_UI(UI_Context *ui_ctx, UI_State state){

}

void render_UI(UI_Context *ui_ctx, DialogueManager *dm){
    pvr_poly_cxt_t cxt;
    pvr_poly_hdr_t hdr;
    pvr_vertex_t vert;

    pvr_poly_cxt_col(&cxt, PVR_LIST_TR_POLY);
    pvr_poly_compile(&hdr, &cxt);

    UI_State active_state;
    
    if(dm->current_menu[UI_INVESTIGATE] == 1){
        active_state = UI_INVESTIGATE;
    } else if (dm->current_menu[UI_NAME] == 1){
        active_state = UI_NAME;
        
    } else if (dm->current_menu[UI_TEXTBOX] == 1 || dm->current_menu[UI_THOUGHT] == 1){
        active_state = UI_TEXTBOX;
    } else if (dm->current_menu[UI_CHOOSE_OPTION] == 1){
        active_state = UI_CHOOSE_OPTION;
    }

    
    if (dm->current_menu[UI_NAME] == 1){
        if (strlen(dm->current_speaker) > 0){
                
            draw_text(dm->current_speaker, 65.0f, 325.0f, 2.4f, PVR_PACK_COLOR(1.0f, 1.0f,1.0f, 0.0f));
            } }


    if(dm->current_menu[UI_TEXTBOX] == 1 || dm->current_menu[UI_TEXTBOX_ONLY] == 1 || dm->current_menu[UI_THOUGHT] == 1){
        if(strlen(dm->current_dialogue) > 0){
            draw_text(dm->current_dialogue, 95.0f, 365.0f, 1.1f, PVR_PACK_COLOR(1.0f, 1.0f, 1.0f, 1.0f));
            }
        }


        pvr_poly_cxt_col(&cxt, PVR_LIST_TR_POLY);
        pvr_poly_compile(&hdr, &cxt);
    if (dm->current_menu[UI_INVESTIGATE] == 1){
        
        for (int i = 0; i < MAX_UI_ELEMENTS; i++){
            if(dm->obj_flag[i] != 1){
                ui_ctx->elements[i].id = i;
                ui_ctx->elements[i].active = true;
                ui_ctx->elements[i].clickable = true;
                ui_ctx->elements[i].x = 100.0f + (i * 140.0f);
                ui_ctx->elements[i].y = 150.0f; /* maybe look into finding this in an op*/
                ui_ctx->elements[i].width = 100.0f;
                ui_ctx->elements[i].height = 100.0f;


            float x =    ui_ctx->elements[i].x;
            float y =    ui_ctx->elements[i].y;
            float w =   ui_ctx->elements[i].width;
            float h =    ui_ctx->elements[i].height;

            uint32_t col = (i == ui_ctx->focused_id) ? PVR_PACK_COLOR(1.0f, 1.0f, 1.0f,1.0f) : PVR_PACK_COLOR(1.0f,1.0f,0.0f,1.0f);
            pvr_prim(&hdr, sizeof(hdr));

            vert.flags = PVR_CMD_VERTEX;
            vert.x = x; vert.y = y; vert.z = 17.0f;
            vert.u = 0.0f; vert.v = 0.0f;
            pvr_prim(&vert, sizeof(vert));

            vert.x = x + w; vert.y = y; vert.z = 17.0f;
            vert.u = 1.0f; vert.v = 0.0f;
            pvr_prim(&vert, sizeof(vert));

            vert.x = x; vert.y = y + h; vert.z = 17.0f;
            vert.u = 0.0f; vert.v = 1.0f;
            pvr_prim(&vert, sizeof(vert));

            vert.flags = PVR_CMD_VERTEX_EOL;
            vert.x = x + w; vert.y = y + h; vert.z = 17.0f;
            vert.u = 1.0f; vert.v = 1.0f;
            pvr_prim(&vert, sizeof(vert));
        } else { 
            ui_ctx->elements[i].active = false;
        }
    }

}
}

 void handle_input_UI(DialogueManager *dm, UI_Context *ui_ctx, cont_state_t *state, PopupCharacter popup_characters[]){
    if(!state) return;

    static uint32_t last_ui_buttons = 0;
    uint32_t button_pressed_this_frame = state->buttons & ~last_ui_buttons;
    


    if(dm->current_menu[UI_TEXTBOX] == 1 || dm->current_menu[UI_TEXTBOX_ONLY] == 1){

        if ((state->buttons & CONT_A) && !(last_ui_buttons & CONT_A)){
            if(dm->waiting_for_input == 1){
            dm->waiting_for_input = 0;

        if (dm->return_pc > 0){
            dm->pc = dm->return_pc;
            dm->return_pc = 0;
            dm->current_menu[UI_INVESTIGATE] = 1;

        }

        } else {
            dm->current_menu[UI_TEXTBOX] = 0;
            dm->current_menu[UI_NAME] = 0;

            memset(dm->current_dialogue, 0, sizeof(dm->current_dialogue));
            memset(dm->current_speaker, 0, sizeof(dm->current_speaker));
            }
        }
    }

    if(dm->current_menu[UI_CHOOSE_OPTION] == 1){
        if (state->buttons & CONT_DPAD_DOWN){
            dm->selected_choice--;
        }
        if (state->buttons & CONT_DPAD_UP){
            dm->selected_choice++;
        }
    }

    if(dm->current_menu[UI_INVESTIGATE] == 1){
        
        if((state->buttons & CONT_DPAD_RIGHT) && !(last_ui_buttons & CONT_DPAD_RIGHT)){
            int next_id = ui_ctx->focused_id;
            for (int attempt = 0; attempt < MAX_UI_ELEMENTS; attempt++){
              next_id = (next_id + 1) % MAX_UI_ELEMENTS;
              if(dm->objects[next_id].file_offset > 0 || (next_id < 16 && popup_characters[next_id].active)){
                ui_ctx->focused_id = next_id;
                break;
              }  
            }   
        }

        if((state->buttons & CONT_DPAD_LEFT) && !(last_ui_buttons & CONT_DPAD_LEFT)){
            int prev_id = ui_ctx->focused_id;
            for(int attempt = 0; attempt < MAX_UI_ELEMENTS; attempt++){
            prev_id = (prev_id - 1 + MAX_UI_ELEMENTS) % MAX_UI_ELEMENTS;
            if(dm->objects[prev_id].file_offset > 0 || (prev_id < 16 && popup_characters[prev_id].active)){
                ui_ctx->focused_id = prev_id;
                break;
            }
        }
    }

        if ((state->buttons & CONT_A) && !(last_ui_buttons & CONT_A)){
            uint8_t selected_obj = ui_ctx->focused_id;
            if (dm->objects[selected_obj].file_offset > 0){
                dm->obj_flag[selected_obj] = 1;

                dm->return_pc = dm->pc;
            
                dm->pc = dm->objects[selected_obj].file_offset;
                dm->current_menu[UI_INVESTIGATE] = 0;
                dm->waiting_for_input = 0;

            for (int i = 0; i < MAX_UI_ELEMENTS; i++){
                ui_ctx->elements[i].active = false;
            }
        }
        }
    }
   
    
    last_ui_buttons = state->buttons;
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



typedef void (*OpcodeFunction)(DialogueManager *dm, PopupCharacter *characters);
OpcodeFunction opcode_function[256]; // Array of function pointers for opcodes


void op_display_dialogue(DialogueManager *dm, PopupCharacter *characters)
{
    uint16_t text_id = readui16(dm);

    get_dialogue(dm, text_id);
    printf("Displaying Dialogue from Text ID %d: %s\n", text_id, dm->current_dialogue);
     printf("DEBUG: Current File POS: 0x%1x\n", dm->pc);
    dm->waiting_for_input = 1;
}

void op_textbox_format(DialogueManager *dm, PopupCharacter *characters){
    uint8_t textbox_arg = read_byte(dm);
    printf("OPCODE[0x03]: snubbed (%02d is textboxFormat)\n", textbox_arg);

}

void op_voice(DialogueManager *dm, PopupCharacter *characters){
    uint8_t char_id     = read_byte(dm);
    uint8_t chapter_dir = read_byte(dm);
    uint8_t group       = read_byte(dm);
    uint8_t voice_id    = read_byte(dm);
    uint8_t arg3        = read_byte(dm);



}

void op_movie(DialogueManager *dm, PopupCharacter *characters){
    uint8_t arg1  = read_byte(dm);
    uint8_t arg2 = read_byte(dm);



    
}

void op_animation(DialogueManager *dm, PopupCharacter *characters){
    uint16_t asset_dir = readui16(dm);
    uint16_t arg2 = readui16(dm);
    uint16_t arg3 = readui16(dm);
    uint8_t  arg4 = read_byte(dm);
    uint8_t  arg5 = read_byte(dm);
    
    char filepath[128];
    int w, h; /* i is like an interval for the current keyframe (Not dealt with yet-- defealt to 0000 plz) */
    int keyframe = 1;
    
    snprintf(filepath, sizeof(filepath), "/cd/media/system/fla_%03d/fla_%03d-[%04d].vq", asset_dir, asset_dir, keyframe);

}

void op_music(DialogueManager *dm, PopupCharacter *characters){
    uint8_t music_id     = read_byte(dm);
    uint8_t damp_factor  = read_byte(dm);
    uint8_t arg3         = read_byte(dm);

    

}

void op_sound_a(DialogueManager *dm, PopupCharacter *characters){
    uint8_t group       = read_byte(dm);
    uint8_t sound_id    = read_byte(dm);
    uint8_t time        = read_byte(dm);

}

void op_sound_b(DialogueManager *dm, PopupCharacter *characters){
    uint8_t sound = read_byte(dm);
    uint8_t time  = read_byte(dm);
 }

void op_trial_camera(DialogueManager *dm, PopupCharacter *characters){}

void op_load_map(DialogueManager *dm, PopupCharacter *characters){}

void op_load_script(DialogueManager *dm, PopupCharacter *characters){
    void pass_scan_scrpt(DialogueManager *dm);


    uint8_t arg_val1 = read_byte(dm);
    uint8_t arg_val2 = read_byte(dm);
    uint8_t arg_val3 = read_byte(dm);

    char filename[64];
    snprintf(filename, sizeof(filename), "/rd/e%02d_%03d_%03d.lin", arg_val1, arg_val2, arg_val3);

    FILE *f = fopen(filename, "rb");
    if(!f){
        printf("File %s not found, restarting current script\n", filename);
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

                if(dm->script_buffer != NULL){
                    free(dm->script_buffer);
                    dm->script_buffer = NULL;
                    }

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
        printf("Loaded Text Script... Start: 0x%X at Text Section 0x%X\n", (unsigned int)dm->script_start_offset, (unsigned int)dm->text_section_offset);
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
        printf("[0x1C]: Restart Script\n");
        dm->pc = dm->script_start_offset;
        dm->waiting_for_input = 0;
}

void op_Sprite(DialogueManager *dm, PopupCharacter *characters){
    uint8_t slot        = read_byte(dm);
    uint8_t char_id     = read_byte(dm);
    uint8_t emotion_id  = read_byte(dm);
    uint8_t sprite_code = read_byte(dm);
    uint8_t cam_code    = read_byte(dm);

    if(slot >= 16)return;
    char vq_path[64];
    
    snprintf(vq_path, sizeof(vq_path), "/rd/bustup_%02d_%02d.vq", char_id, emotion_id); /*lmk when this breaks too (Trialshav different files duh)*/

    if(characters[slot].texture !=NULL){
        pvr_mem_free(characters[slot].texture);
        characters[slot].texture = NULL;
    }
    
    //rember this
    int w = 512;
    int h = 512;
    characters[slot].texture = load_vqv(vq_path, &w, &h);
    if(!characters[slot].texture){
        characters[slot].active = 0;
        return;
    }
    
    characters[slot].char_id = char_id;
    characters[slot].emotion_id = emotion_id;
    characters[slot].width = w;
    characters[slot].height = h;
    

    characters[slot].x = (slot - 2.0f)*120.0f;
    characters[slot].y = 0.0f;
    characters[slot].z = 5.0f;

    characters[slot].angle = 90.0f;

    sprite_code_act(characters, slot, sprite_code);
    camera_opcode_act(characters, slot);

}

void op_speaking(DialogueManager *dm, PopupCharacter *characters){
    uint8_t char_id = read_byte(dm);
    printf("SPEAKING !!!!: 0x%02X\n", char_id);
    int found = -1;
    for (int i = 0; i < REGISTRY_SIZE; i++){
        if(character_registry[i].char_id == char_id){
            found = i;
            break;
        }
    }
    if (found == -1){
        printf("NO SPEAKER FOUND?!!\n");
        return;
    }

    strcpy(dm->current_speaker, character_registry[found].character_name);
}

void op_change_ui(DialogueManager *dm, PopupCharacter *characters){
    uint8_t element = read_byte(dm);
    uint8_t state   = read_byte(dm);

    printf("ChangeUI: 0x%02X --> State: %d\n", element, state);

    dm->current_menu[element] = state;
    set_UI(&ui_ctx, state);

}

void op_set_flag(DialogueManager *dm, PopupCharacter *characters){
    uint16_t flag_id     = readui16(dm);
    uint8_t flag_state  = read_byte(dm);

    dm->flags[flag_id] = flag_state;
    dm->last_flag_state = flag_state;
    printf("Set Flag ID: 0x%02X --> State: 0x%d \n", flag_id, flag_state);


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

void op_show_background(DialogueManager *dm, PopupCharacter *characters){
    uint8_t arg1 = read_byte(dm);
    uint8_t arg2 = read_byte(dm);
    uint8_t arg3 = read_byte(dm);
    
}

void op_set_gamestate(DialogueManager *dm, PopupCharacter *characters){
    uint8_t game_state      = read_byte(dm);
    uint8_t command_byte    = read_byte(dm);
    uint16_t value          = readui16(dm);

    dm->current_mode = game_state;

    switch (command_byte)
    {
    case 0: //SET = 0, ADD = 1, SUB = 2
        dm->state_variable[game_state] = value;
        break;
    case 1:
        dm->state_variable[game_state] += value;
        break;

    case 2:
        dm->state_variable[game_state] -= value;
        break;

    default: //I would rather want this thing break violently but not rn
        break;
    }


}

void op_goto_label(DialogueManager *dm, PopupCharacter *characters){
    uint16_t target_label = readui16(dm);

    for(int i = 0; i < dm->label_count; i++){
        if(dm->labels[i].label_id == target_label){
            dm->pc = dm->labels[i].file_offset;
            printf("Unconditonal Jump to label %d --> New POS: 0x%lx ---\n", target_label, (unsigned long)dm->pc);
            return;
        }
    }
    printf("ERROR: goto label %d was not found!!\n", target_label);
    dm->pc -= 2;
}

void op_cond_jump_label(DialogueManager *dm, PopupCharacter *characters){
    uint8_t flag_id           = readui16(dm);
    uint8_t expected_state  = read_byte(dm);
    uint8_t value_if_true   = read_byte(dm);
    printf("CheckFlagA: ID: 0x%02X --> %d (Current: %d)...", flag_id, expected_state, dm->flags[flag_id]);
    if (dm->flags[flag_id] == expected_state){
        bool found = false;
        dm->last_flag_state = value_if_true;
       for(int i = 0; i < dm->label_count; i++){
            if(dm->labels[i].label_id == value_if_true){
                dm->pc = dm->labels[i].file_offset;
                printf("  --> Condition Met! Jumping to Label %d (POS: 0x%lX)\n", expected_state, (unsigned long)dm->pc);
                found = true;
                return;
            }
            if(!found){ printf("ERROR: Target Label %d not found!!\n", expected_state);
            } else {
                dm->last_flag_state = 0;
                printf("  --> Condition False! Continue with execution... \n");
            }
        }
    }
}

void If_flag_check(DialogueManager *dm, PopupCharacter *characters){
    int flag_check = (dm->last_flag_state != 0) ? 1 : 0;
    if(flag_check == 1){
        op_goto_label(dm, characters);
    }
}

void op_CheckFlagB(DialogueManager *dm, PopupCharacter *characters){
    uint16_t flag_id         = readui16(dm);
    uint16_t value_if_true  = readui16(dm);
    uint8_t expected_state  = read_byte(dm);

    printf("CheckFlagB: ID: 0x%02X --> %d (Current: %d)...", flag_id, expected_state, dm->flags[flag_id]);
    if(dm->flags[flag_id] == expected_state){
        dm->flags[flag_id] = value_if_true;
        dm->last_flag_state = value_if_true;
        
        for(int i = 0; i < dm->label_count; i++){
            if(dm->labels[i].label_id == expected_state){
                dm->pc = dm->labels[i].file_offset;
                printf("  --> Condition Met! Jumping to Label %d (POS: 0x%lX)\n", expected_state, (unsigned long)dm->pc);
                return;
            } printf("ERROR: Target Label %d not found!!\n", expected_state);
        } 
        
    }
    else{
        printf("  --> Condition False! Continue with execution... \n");
    }
}

void op_wait_frame(DialogueManager *dm, PopupCharacter *characters){
////
//
//
///
////
////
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
    opcode_function[0x03] = op_textbox_format;

    
    opcode_function[0x19] = op_load_script;
    opcode_function[0x1C] = op_restart_script;
    opcode_function[0x1E] = op_Sprite;
    opcode_function[0x21] = op_speaking;
    opcode_function[0x25] = op_change_ui;
    opcode_function[0x26] = op_set_flag;
    opcode_function[0x27] = op_check_character;
    opcode_function[0x29] = op_check_object;
    opcode_function[0x2A] = op_check_label;
    opcode_function[0x2B] = op_set_option;
    opcode_function[0x30] = op_show_background;
    opcode_function[0x33] = op_set_gamestate;
    opcode_function[0x34] = op_goto_label;
    opcode_function[0x35] = op_cond_jump_label;
    opcode_function[0x36] = op_CheckFlagB;
    opcode_function[0x3B] = op_wait_frame;
    opcode_function[0x3C] = If_flag_check;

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
            uint16_t label_id = (uint16_t)(dm->script_buffer[scan_pc] << 8 | dm->script_buffer[scan_pc+ 1]);
            
            
            if(dm->label_count < 256){
                dm->labels[dm->label_count].label_id = label_id;
                dm->labels[dm->label_count].file_offset = scan_pc;
                printf("First Read Label ID: %d --> Offset 0x%lX\n",label_id, (unsigned long)scan_pc);
                dm->label_count++;
            }

        }   // The Following adds Object and Character branching paths within one file
            // 'Chr' and 'objects' follow format of labels... sorry.
        else if(opcode == 0x27){
            if(scan_pc + 1 > dm->script_size) break;
            uint8_t char_id = dm->script_buffer[scan_pc++];
            dm->Chr[char_id].file_offset = scan_pc;
            printf("First Read CHAR_ID: 0x%02X --> Offset: 0x%lX\n", char_id, (unsigned long)scan_pc);
        }
        else if (opcode == 0x29){
            if(scan_pc + 1 > dm->script_size) break;
            uint8_t object_id = dm->script_buffer[scan_pc++];
            dm->objects[object_id].file_offset = scan_pc;
            printf("First Read OBJECT: 0x%02X --> Offset: 0x%0lX\n", object_id, (unsigned long)scan_pc);
        }
        else{scan_pc += opcode_args[opcode];}
    }
    printf("Scan complete: Indexed %d Labels ---\n", dm->label_count);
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
    int in_tag = 0;

    if( curr + 1 < dm->script_size && dm->script_buffer[curr] == 0xFF && dm->script_buffer[curr + 1] == 0xFE){
        curr+= 2; // This addition gets rid of like header bytes for each  
    }

    while (i < 2047 && curr < dm->script_size){
        uint8_t c = dm->script_buffer[curr++];
        if (c == 0){
            if(curr >= dm->script_size || dm->script_buffer[curr] == 0){
                break;
            }
            continue;
        }
        

        if (c == '<'){
            in_tag = 1;
        }
        if (c == '>'){
            in_tag = 0;
            continue;
        }
        if (in_tag) {
            continue;
        }
        if (c < 32) continue;
        dm->current_dialogue[i++] = (char)c;
    }
    dm->current_dialogue[i] = '\0';
}

void render_choose_option(DialogueManager *dm){
    float start_x   = 120.0f;
    float start_y   = 140.0f;
    float box_w     = 400.0f;
    float box_h     = 45.0f;
    float spacing   = 12.0f;
    pvr_poly_cxt_t cxt;
    pvr_poly_hdr_t hdr;
    pvr_vertex_t vert;
     
    pvr_poly_cxt_col(&cxt, PVR_LIST_TR_POLY);
    pvr_poly_compile(&hdr, &cxt);
    int count = (dm->choice_count > 0) ? dm->choice_count : 2;

    for(int i = 0; i < count; i++){
        float y = start_y + (i * (box_h + spacing));
        pvr_prim(&hdr, sizeof(hdr));
        float r, g, b, a;
        if(i == dm->selected_choice){
            r = 1.0f; g = 1.0f; b = 0.2f; a= 0.5f;
        } else {r = 0.1f; g = 0.1f; b= 0.1f; a = 0.2f;}
    }

}


void update_script(DialogueManager *dm, PopupCharacter popup_characters[])
{
    if(dm->current_menu[UI_INVESTIGATE] == 1 || dm->waiting_for_input == 1 ||dm->script_finished){
        return;
    }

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
        
            if (opcode == 0x1A){
            dm->script_finished = 1;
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
                printf("Unknown Opcode: 0x%02X,at POS 0x%lX (skipped %d bytes) Consult Opcode_function[opcode]...\n", opcode, current_pos, args_to_skip);
                dm->pc += args_to_skip;
                if (args_to_skip == 0 && opcode == 0){
                printf(" (args_to_skip == 0 && opcode == 0)\n");
                break;
                }
        }
    }
}}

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



    float w2 = c->width / 2.0f;
    float h2 = c->height / 2.0f;

    float points[4][3] = {
        {-w2, -h2, 0.0f}, {w2, -h2, 0.0f}, {-w2, h2, 0.0f}, {w2, h2, 0.0f}};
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
    
}




// ======================================================================================================================================= //
// == The One Big Main File                                                                                                             == //
// ======================================================================================================================================= //

int main(int argc, char *argv[])
{

    pvr_init_defaults();
    pvr_set_bg_color(0.0f, 0.0f, 0.0f);
    fs_romdisk_mount("/rd", romdisk, 0); // Mount the romdisk containing assets
    font_tex = load_vqv("/rd/font.vq", &font_tex_w, &font_tex_h);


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

    
    memset(&ui_ctx, 0, sizeof(UI_Context));

    // here will be a main menu hopefully and then it will load whatever file it wants smh.

    // Initial file uploader... 

    FILE *f = fopen("/rd/e00_000_000.lin", "rb");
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
    
    dm->script_finished = 0;



    printf("Initializing Monokuma...\n");

    int w, h;
    strcpy(popup_characters[0].name, "MONOKUMA");
    popup_characters[0].texture = load_vqv("/rd/MONOKUMA.vq", &w, &h);

    popup_characters[0].width = 1024.0f;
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

            handle_input_UI(dm, &ui_ctx, state, popup_characters);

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


            last_buttons = state->buttons;
        }

        update_script(dm, popup_characters);
        for (int i = 0; i < 16; i++)
        {
            update_popup_character(&popup_characters[i]);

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


        for (int i = 0; i < 16; i++){
            if (dm->current_menu[UI_CHOOSE_OPTION] == 1)
            {
                render_choose_option(dm);
            }
        }

// -----------------------------------------------------------------------

        render_UI(&ui_ctx, dm);

        pvr_list_finish();
        pvr_scene_finish();
    }

    return 0;
}
