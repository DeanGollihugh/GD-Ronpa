//====================================================================================//
//                   Lin.C :A lin intrepreter... For Dreamcast?    ===================//
//              Gamersonic420                                            ===========//
//=================================================================================//
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
                                                //This is a seperate thing I need later
typedef struct {
    FILE *file;
    int waiting_for_input; 
    uint32_t text_section_offset;
    uint32_t opcode_base_offset;
    char current_speaker[32];
    char current_dialogue[512];
    int script_finished;          

} DialogueManager;

typedef struct {
    uint8_t char_id;
    uint8_t emotion_id;
    uint8_t pos_id;
}PopupCharacter;

uint8_t read_byte(FILE *f){
    uint8_t byte;
    fread(&byte, sizeof(uint8_t), 1, f);
    return byte;
}

uint16_t readui16(FILE *f){
    uint8_t buffer[2];
    fread(buffer, 1, 2, f);
    return (uint16_t)(buffer[0] | (buffer[1] << 8));

}
typedef void (*OpcodeFunction)(DialogueManager *dm, PopupCharacter *characters);
OpcodeFunction opcode_function[256]; 

int opcode_args[256] = {0};
void init_opcode_table(){

    opcode_args[0x00] = 2;
    opcode_args[0x01] = 3;
    opcode_args[0x02] = 2;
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
    opcode_args[0x1B] = 3; // Run Script (handled separately since it changes the flow of execution)
    opcode_args[0x1C] = 3; // Restart Script
    opcode_args[0x1E] = 5; // Sprite
    opcode_args[0x1F] = 7; // ScreenFlash
    opcode_args[0x20] = 5; // SpriteFlash
    opcode_args[0x21] = 1; // Speaker
    opcode_args[0x22] = 3; // ScreenFade
    opcode_args[0x23] = 5; // Object state
    opcode_args[0x25] = 2; // ChangeUI
    opcode_args[0x26] = 3; // SetFlag
    opcode_args[0x27] = 1; // check character
    opcode_args[0x29] = 1; // check object
    opcode_args[0x2A] = 2; // check label
    opcode_args[0x2B] = 1; // check option
    opcode_args[0x2C] = 2; // End of Jump (after choices)
    opcode_args[0x2D] = -1; // camera flash?
    opcode_args[0x2E] = 2; // Camera chake
    opcode_args[0x2F] = 10; // NULL
    opcode_args[0x30] = 3; // Showbackground
    opcode_args[0x32] = 1; // truyh bullets
    opcode_args[0x33] = 4; // SetGameState
    opcode_args[0x34] = 2; // go to label
    opcode_args[0x35] = - 1; // jump to label
    opcode_args[0x36] = -1; // call label

    opcode_args[0x38] = -1; // set monokuma mode
    opcode_args[0x39] = 5; // set monokuma pose
    opcode_args[0x3A] = 0; // wait for input (handled separately since it changes the flow of execution)
    opcode_args[0x3B] = 0; // set cursor pos
    opcode_args[0x3C] = 0; // set textbox pos
    opcode_args[0x4B] = -1; // set textbox size
    opcode_args[0x4C] = 0; // set text speed
    opcode_args[0x4D] = -1; // set text color

    opcode_args[0x70] = 0; // Wait huh
}

int main(){
init_opcode_table();

//=========================================//
//  Opcodes to functions

opcode_function[0x70] = 
}