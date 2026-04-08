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
#include <kos.h>
#include <kmg/kmg.h>
#include <dc/biosfont.h>
#include <dc/pvr/pvr_txr.h>

KOS_INIT_FLAGS(INIT_DEFAULT);
bool dc_running = true;
extern uint8_t romdisk[];


// ======================================================================================================================================= //
// == Structs and tools for the junk drawer                                                                                             == //
// ======================================================================================================================================= //

typedef struct {
    uint32_t color;
    uint8_t char_id;
    uint8_t emotion_id;
    uint8_t pos_id;
    

    char name[32];
    float x, y, z;
    int width, height;
    float angle;                     //( 0 = UP, 90 = FLAT)
    float target_angle;
    float velocity; 
    pvr_ptr_t texture;
    int active;                     //Is this character active? 1 = yes, 0 = no
    
} PopupCharacter;

PopupCharacter popup_characters[16]; //A bundle of 16 students (phuphuphu)

typedef struct{
    uint8_t char_id;
    const char character_name[32];
    const char *vqv_path;
}CharacterMap;

CharacterMap character_registry[] = {
    {0x00, "MONOKUMA", "/rd/MONOKUMA.vq"},
    {0x02, "MONOMONO", "/rd/monomono.vq"},
// None of these guys exist //
};

typedef struct{
    float x, y;
    float width, height;
    pvr_ptr_t txr;
} PopupBackground;


typedef struct {
    FILE *file; 
    int waiting_for_input; // 1 = Press A to continue 
    uint16_t text_id;
    uint32_t text_section_offset;  
    uint32_t script_start_offset;       
    uint32_t opcode_base_offset;
    char current_speaker[32];
    char current_dialogue[2048];
    int window_visible;
    int script_finished;           // 1obv
    
} DialogueManager; // gamestate for story time

// ======================================================================================================================================= //
// == 1byte and 2byte readers for .lin reading.                                                                                         == //
// ======================================================================================================================================= //


//unit8 reads 1 byte, uint16 reads 2 bytes. they help...
uint8_t read_byte(FILE *f){
    uint8_t b;
    if(fread(&b, sizeof(uint8_t), 1, f) != 1) return 0;
    return b;
}

uint16_t readui16(FILE *f){
    uint8_t b[2];
    if(fread(b, sizeof(uint8_t), 2, f) != 2) return 0;
    return (uint16_t)(b[0] << 8 | (b[1]));

}

uint32 read32(FILE *f){
    uint8_t b[4];
    if(fread(b, sizeof(uint8_t), 4, f) != 4) return 0;
    return (uint32_t)(b[0] | (b[1] << 8) | (b[2] << 16) | (b[3] << 24));
}

// ======================================================================================================================================= //
// Sorry, I'm really lazy but the layout for this section is function                                                                   == //
//  -   get_dialogue                                                                                                                    == //
//  -   op_display_dialogue                                                                                                             == //
//  -   draw & update "character"                                                                                                                   == // 
//  -   update script                                                                                                     == //
// ======================================================================================================================================= //

void get_dialogue(DialogueManager *dm, uint16_t text_id); // lol

typedef void (*OpcodeFunction)(DialogueManager *dm, PopupCharacter *characters);
OpcodeFunction opcode_function[256]; // Array of function pointers for opcodes

void op_display_dialogue(DialogueManager *dm, PopupCharacter *characters) {
    uint16_t text_id = readui16(dm->file);

    get_dialogue(dm, text_id);
    printf("Displaying Dialogue from Text ID %d: %s\n", text_id, dm->current_dialogue);
    dm->waiting_for_input = 1; // Wait for player to press A before continuing
    printf("DEBUG: Current File POS: 0x%1x%\n", ftell(dm->file));

}
int opcode_args[256] = {0};
void init_opcode_table(){

   // yeah this gets nuked later


    opcode_args[0x00] = 2;
    opcode_args[0x01] = 3; //load sprite
    opcode_args[0x02] = 0; //
    opcode_args[0x03] = 1;
    opcode_args[0x04] = 4;
    opcode_args[0x05] = 2;
    opcode_args[0x06] = 8;
    opcode_args[0x08] = 5;
    opcode_args[0x09] = 3;
    opcode_args[0x0A] = 3;
    opcode_args[0x0B] = 2;
    opcode_args[0x0C] = 2;
    opcode_args[0x0D] = 3;
    opcode_args[0x0E] = 2;
    opcode_args[0x0F] = 3;
    opcode_args[0x10] = 3;
    opcode_args[0x11] = 4;
    opcode_args[0x14] = 3; // "Trial camera"
    opcode_args[0x15] = 3; //Load Map
    opcode_args[0x19] = 3; // Load Script (handled separately since it changes the file being read)
    opcode_args[0x1A] = 0; // End Script (just stop reading, no args)
    opcode_args[0x1B] = 0; // Run Script (handled separately since it changes the flow of execution)
    opcode_args[0x1C] = 3; // Restart Script
    opcode_args[0x1E] = 5; // Sprite
    opcode_args[0x1F] = 7; // ScreenFlash
    opcode_args[0x20] = 5; // SpriteFlash
    opcode_args[0x21] = 1; // Speaker
    opcode_args[0x22] = 3; // ScreenFade
    opcode_args[0x23] = 5; // Object state
    opcode_args[0x25] = 2; // ChangeUI
    opcode_args[0x26] = 3; // SetFlag
    opcode_args[0x27] = 3; // check character
    opcode_args[0x29] = 1; // check object
    opcode_args[0x2A] = 2; // check label
    opcode_args[0x2B] = 2; // check option
    opcode_args[0x2C] = 2; // End of Jump (after choices)
    opcode_args[0x2D] = 0; // camera flash?
    opcode_args[0x2E] = 2; // Camera chake
    opcode_args[0x2F] = 10; // NULL
    opcode_args[0x30] = 3; // Showbackground
    opcode_args[0x32] = 1; // truyh bullets
    opcode_args[0x33] = 4; // SetGameState
    opcode_args[0x34] = 2; // go to label
    opcode_args[0x35] = 2; // jump to label
    opcode_args[0x36] = 2; // call label

    opcode_args[0x38] = 0; // set monokuma mode
    opcode_args[0x39] = 5; // set monokuma pose
    opcode_args[0x3A] = 0; // wait for input (handled separately since it changes the flow of execution)
    opcode_args[0x3B] = 0; // set cursor pos
    opcode_args[0x3C] = 0; // set textbox pos
    opcode_args[0x4B] = 0; // set textbox size
    opcode_args[0x4C] = 0; // set text speed
    opcode_args[0x4D] = 0; // set text color

    opcode_args[0x70] = 0; // Wait huh


// ======================================================================================================================================= //
// == Opcodes to functions                                                                                                              == //
// ======================================================================================================================================= //

    opcode_function[0x02] = op_display_dialogue;


}



pvr_ptr_t load_vqv(const char *filename, int *width, int *height) {
    FILE *f = fopen(filename, "rb");

    if (!f) {
        printf("Failed to open VQV file: %s\n", filename);
        return NULL;
    }
    fseek(f, 0, SEEK_END);
    size_t size = ftell(f);
    fseek(f,0, SEEK_SET);

    pvr_ptr_t txr = pvr_mem_malloc(size);
    fread(txr, 1, size, f);
    fclose(f);

    *width = 256;
    *height = 256;

    return txr;
}

void get_dialogue(DialogueManager *dm, uint16_t text_id ){
    long file_pos = ftell(dm->file);
    uint32_t text_section_offset = dm->text_section_offset;

    uint32_t pointer_location = dm->text_section_offset + (text_id * 4);
    fseek(dm->file, pointer_location, SEEK_SET);

    uint32_t string_offset = 0;
    fread(&string_offset, 4, 1, dm->file);
    fseek(dm->file, text_section_offset + string_offset, SEEK_SET);


    int i = 0;
    int c;
    while (i < 2047){
        c = fgetc(dm->file);
        if(c == EOF ) break;
        if(c == 0) {
            int next = fgetc(dm->file);
            if(next == 0 || next == EOF) {
                break;
            }
            fseek(dm->file, -1, SEEK_CUR);
            continue;
        }
        dm->current_dialogue[i++] = c;
    }
    dm->current_dialogue[i] = '\0'; 

    fseek(dm->file, file_pos, SEEK_SET);
}

void draw_textbox_bg(){
    pvr_poly_cxt_t cxt;
    pvr_poly_hdr_t hdr;
    pvr_vertex_t vert;
    pvr_poly_cxt_txr(&cxt, PVR_LIST_TR_POLY, PVR_TXRFMT_ARGB4444 | PVR_TXRFMT_VQ_ENABLE |PVR_TXRFMT_TWIDDLED , 512, 256, ((uint8_t*)popup_characters[0].texture), PVR_FILTER_BILINEAR);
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

    vert.x = 562; //50 + width of 512
    vert.y = 350;
    vert.u = 1.0f;
    vert.v = 0.0f;
    pvr_prim(&vert, sizeof(vert));

    vert.x = 50;
    vert.y = 606; //350 + height of 256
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
// == draw_text is a Placeholder and is broken                                                                  == //
// ======================================================================================================================================= //
/*

void draw_text(float x, float y, const char *text) {
    while (*text) {
        char c = *text++;
        if (c >= 32 && c <= 126) { 
            bfont_draw_str(c, x, y, PVR_PACK_COLOR(1.0f, 1.0f, 1.0f, 1.0f));
            x += 16; // Move to the next character position (16x16 font Placeholder)
        }
    }
}
    
*/

void update_script(DialogueManager *dm, PopupCharacter popup_characters[]){

while (!dm->script_finished && !dm->waiting_for_input) {

long current_pos = ftell(dm->file);
int byte = fgetc(dm->file);
    if (byte == EOF){
        dm->script_finished = 1;
        break;
}
uint8_t opcode = (uint8_t)byte;
    if(opcode == 0x70){
    int next_byte = fgetc(dm->file);
    if(next_byte == EOF) break;
    opcode = (uint8_t)next_byte;
}
    if(opcode == 0x1A){dm->script_finished = 1; break;}
    if(opcode == 0x3A){dm->waiting_for_input = 1; break;}

if(opcode_function[opcode]!= NULL){
    opcode_function[opcode](dm, popup_characters);
} else {
    int args_to_skip = opcode_args[opcode];
    fseek(dm->file, args_to_skip, SEEK_CUR);
    printf("Unknown Opcode: 0x%02X,at POS 0x%1X (skipped %d bytes) Consult Opcode_function[opcode] Idiot...\n", opcode, current_pos, args_to_skip);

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


 void update_popup_character(PopupCharacter *character) {

    if (character->active) {
        float force = (character ->target_angle - character->angle) * 0.15; // Spring force
        character -> velocity = (character ->velocity + force) * 0.8;       // Damping
        character->angle += character->velocity;
        if (fabs(character->velocity) < 0.05 && fabs(force) < 0.01) {
            character->angle = character->target_angle;                     // Snap to target
            character->velocity = 0;
        }
    }
    }

void draw_popup_character(PopupCharacter *c){
    pvr_poly_cxt_t cxt;
    pvr_poly_hdr_t hdr;
    pvr_vertex_t vert;
    pvr_poly_cxt_txr(&cxt, PVR_LIST_TR_POLY, PVR_TXRFMT_ARGB4444 | PVR_TXRFMT_VQ_ENABLE |PVR_TXRFMT_TWIDDLED , c->width, c->height, ((uint8_t*)c->texture), PVR_FILTER_BILINEAR);
    pvr_poly_compile(&hdr, &cxt);
    pvr_prim(&hdr, sizeof(hdr));

    float angle_rad = c->angle * (3.14159f / 180.0f);
    float current_height = c->height * cosf(angle_rad);
    float y_offset = (c->y + c->height-current_height);

    // TOP LEFT VERTEX
    vert.flags = PVR_CMD_VERTEX;
    vert.x = c->x;
    vert.y = y_offset;
    vert.z = c->z;
    vert.u = 0.0f;
    vert.v = 0.0f;
    vert.argb = PVR_PACK_COLOR(1.0f, 1.0f, 1.0f, 1.0f);
    pvr_prim(&vert, sizeof(vert));

    // TOP RIGHT VERTEX
    vert.x = c->x + c->width;
    vert.y = y_offset;
    vert.u = 1.0f;
    vert.v = 0.0f;
    pvr_prim(&vert, sizeof(vert));

    // BOTTOM LEFT VERTEX
    vert.x = c->x;
    vert.y = c->y + c->height;
    vert.u = 0.0f;
    vert.v = 1.0f;
    pvr_prim(&vert, sizeof(vert));

    // BOTTOM RIGHT VERTEX
    vert.flags = PVR_CMD_VERTEX_EOL;


    vert.x = c->x + c->width;
    vert.y = c->y + c->height;
    vert.u = 1.0f; //9365f
    vert.v = 1.0f;
    pvr_prim(&vert, sizeof(vert));
}




void op_spawn_character(DialogueManager *dm, PopupCharacter *characters) {
    uint8_t char_id, emotion_id, pos_id;
    fread(&char_id, sizeof(uint8_t), 1, dm->file);
    fread(&emotion_id, sizeof(uint8_t), 1, dm->file);
    fread(&pos_id, sizeof(uint8_t), 1, dm->file);


    if (char_id < sizeof(character_registry) / sizeof(CharacterMap)) {
        CharacterMap *map = NULL;
        for(int i = 0; i < sizeof(character_registry) / sizeof(CharacterMap); i++) {
            if(character_registry[i].char_id == char_id) {
                map = &character_registry[i];
                break;
            }
        }
        if(map){
            for (int i = 0; i < 16; i++) {
                if (!characters[i].active) {
                    strcpy(characters[i].name, map->character_name);
                    characters[i].texture = load_vqv(map->vqv_path, &characters[i].width, &characters[i].height);
                    characters[i].x = 100.0f + (pos_id * 150.0f);
                    characters[i].y = 300.0f;
                    characters[i].z = 5.0f;
                    characters[i].angle = 0.0f;
                    characters[i].target_angle = 0.0f;
                    characters[i].active = 1;
                    break;
                }
            }
        }

    }
}

// ======================================================================================================================================= //
// == The One Big Main File                                                                                                             == //
// ======================================================================================================================================= //

int main(int argc, char *argv[]) {

    pvr_init_defaults();
    fs_romdisk_mount("/rd", romdisk, 0); // Mount the romdisk containing assets

    printf("Initializing opcode table...\n");
    init_opcode_table();



    DialogueManager *dm =
    (DialogueManager*)malloc(sizeof(DialogueManager));
    if (dm == NULL){
        printf("Failed to allocate memory for DialogueManager.\n");
        return -1;
    }
    memset(dm, 0, sizeof(DialogueManager));

    printf("Reading script...\n");
    dm->file = fopen("/rd/e00_000_000.lin", "rb");
    fseek(dm->file, 0, SEEK_SET);
    uint32_t script_type = read32(dm->file);
    dm->script_start_offset = read32(dm->file);
    if(script_type == 0){
        uint32_t file_size = read32(dm->file);
        dm->text_section_offset = file_size;
        printf("Loaded Text-Less File... Header Size: 0x%02X\n", dm->script_start_offset);
    } else if(script_type == 1){
        dm->text_section_offset = read32(dm->file);
        uint32_t file_size = read32(dm->file);
        printf("Loaded Text Script, Start: 0x%02X\n", dm->script_start_offset, dm->text_section_offset);
    } else if (script_type == 2){
        dm->text_section_offset = read32(dm->file);
        printf("Type 2 Script (the good kind): Start: 0x%02X\n", dm->script_start_offset);
    } 
    else {
        printf("ERROR! Unknown Script Type?? %d\n", script_type);
    }
    fseek(dm->file, dm->script_start_offset, SEEK_SET);


    dm->waiting_for_input = 0;
    dm->window_visible = 0;
    dm->script_finished = 0;

    strcpy(dm->current_speaker, "MONOKUMA");
    strcpy(dm->current_dialogue, ""); // Placeholder dialogue

    printf("Initializing Monokuma...\n");

	int w, h;
	strcpy(popup_characters[0].name, "MONOKUMA");
	popup_characters[0].texture = load_vqv("/rd/MONOKUMA.vq", &w, &h);

	popup_characters[0].width = 1024.0f;  // (float)w previously idk
	popup_characters[0].height = 1024.0f;
	popup_characters[0].x = 0.f;
	popup_characters[0].y = 0.f;
	popup_characters[0].z = 5.0f;
	popup_characters[0].active = 1;

    if(popup_characters[0].texture != NULL) {
        static int once = 0;
        if(!once) {
            printf("Monokuma texture loaded successfully! at %p\n", popup_characters[0].texture);
            once = 1;
        }
    }

    maple_device_t *cont;
    cont_state_t *state;
    uint32_t last_buttons = 0;


    //Loop
    while(dc_running) {
        cont = maple_enum_type(0, MAPLE_FUNC_CONTROLLER);



            if(cont) {
                state = (cont_state_t*)maple_dev_status(cont);
                if((state->buttons & CONT_A) && !(last_buttons & CONT_A)) {
                    if(dm->waiting_for_input) {
                        dm->waiting_for_input = 0;
                    }
                }
                last_buttons = state->buttons;
            }


        update_script(dm, popup_characters);
        for(int i = 0; i < 16; i++) {
            update_popup_character(&popup_characters[i]);
            if(dm->window_visible) {
                // If the dialogue window is visible, we could also update its position/animation here

                //(was) commented out

                //draw_textbox_bg();
                //draw_text(100, 400, dm.current_dialogue);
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
        for(int i = 0; i < 16; i++) {
            if(popup_characters[i].active) {
                draw_popup_character(&popup_characters[i]);
            }}

        pvr_list_finish();
        pvr_scene_finish();

        if(dm->window_visible){
            bfont_draw_str(vram_s + (400*640 + 50), 640, 1, dm->current_speaker);
            bfont_draw_str(vram_s + (430*640 + 50), 640, 1, dm->current_dialogue);
        }
    }

    return 0;
 }
