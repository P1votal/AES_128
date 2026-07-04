#include <stdio.h>
#include <string.h>

#define Nb 4
#define Nk 4
#define Nr 10

 
// substitution bopx
const unsigned char sbox[16][16] =   {
{0x63, 0x7c, 0x77, 0x7b, 0xf2, 0x6b, 0x6f, 0xc5, 0x30, 0x01, 0x67, 0x2b, 0xfe, 0xd7, 0xab, 0x76}, 
{0xca, 0x82, 0xc9, 0x7d, 0xfa, 0x59, 0x47, 0xf0, 0xad, 0xd4, 0xa2, 0xaf, 0x9c, 0xa4, 0x72, 0xc0}, 
{0xb7, 0xfd, 0x93, 0x26, 0x36, 0x3f, 0xf7, 0xcc, 0x34, 0xa5, 0xe5, 0xf1, 0x71, 0xd8, 0x31, 0x15}, 
{0x04, 0xc7, 0x23, 0xc3, 0x18, 0x96, 0x05, 0x9a, 0x07, 0x12, 0x80, 0xe2, 0xeb, 0x27, 0xb2, 0x75}, 
{0x09, 0x83, 0x2c, 0x1a, 0x1b, 0x6e, 0x5a, 0xa0, 0x52, 0x3b, 0xd6, 0xb3, 0x29, 0xe3, 0x2f, 0x84}, 
{0x53, 0xd1, 0x00, 0xed, 0x20, 0xfc, 0xb1, 0x5b, 0x6a, 0xcb, 0xbe, 0x39, 0x4a, 0x4c, 0x58, 0xcf}, 
{0xd0, 0xef, 0xaa, 0xfb, 0x43, 0x4d, 0x33, 0x85, 0x45, 0xf9, 0x02, 0x7f, 0x50, 0x3c, 0x9f, 0xa8}, 
{0x51, 0xa3, 0x40, 0x8f, 0x92, 0x9d, 0x38, 0xf5, 0xbc, 0xb6, 0xda, 0x21, 0x10, 0xff, 0xf3, 0xd2}, 
{0xcd, 0x0c, 0x13, 0xec, 0x5f, 0x97, 0x44, 0x17, 0xc4, 0xa7, 0x7e, 0x3d, 0x64, 0x5d, 0x19, 0x73}, 
{0x60, 0x81, 0x4f, 0xdc, 0x22, 0x2a, 0x90, 0x88, 0x46, 0xee, 0xb8, 0x14, 0xde, 0x5e, 0x0b, 0xdb}, 
{0xe0, 0x32, 0x3a, 0x0a, 0x49, 0x06, 0x24, 0x5c, 0xc2, 0xd3, 0xac, 0x62, 0x91, 0x95, 0xe4, 0x79}, 
{0xe7, 0xc8, 0x37, 0x6d, 0x8d, 0xd5, 0x4e, 0xa9, 0x6c, 0x56, 0xf4, 0xea, 0x65, 0x7a, 0xae, 0x08},
{0xba, 0x78, 0x25, 0x2e, 0x1c, 0xa6, 0xb4, 0xc6, 0xe8, 0xdd, 0x74, 0x1f, 0x4b, 0xbd, 0x8b, 0x8a}, 
{0x70, 0x3e, 0xb5, 0x66, 0x48, 0x03, 0xf6, 0x0e, 0x61, 0x35, 0x57, 0xb9, 0x86, 0xc1, 0x1d, 0x9e}, 
{0xe1, 0xf8, 0x98, 0x11, 0x69, 0xd9, 0x8e, 0x94, 0x9b, 0x1e, 0x87, 0xe9, 0xce, 0x55, 0x28, 0xdf}, 
{0x8c, 0xa1, 0x89, 0x0d, 0xbf, 0xe6, 0x42, 0x68, 0x41, 0x99, 0x2d, 0x0f, 0xb0, 0x54, 0xbb, 0x16}  
};

const unsigned char rsbox[16][16] =  { 
{0x52, 0x09, 0x6a, 0xd5, 0x30, 0x36, 0xa5, 0x38, 0xbf, 0x40, 0xa3, 0x9e, 0x81, 0xf3, 0xd7, 0xfb}, 
{0x7c, 0xe3, 0x39, 0x82, 0x9b, 0x2f, 0xff, 0x87, 0x34, 0x8e, 0x43, 0x44, 0xc4, 0xde, 0xe9, 0xcb}, 
{0x54, 0x7b, 0x94, 0x32, 0xa6, 0xc2, 0x23, 0x3d, 0xee, 0x4c, 0x95, 0x0b, 0x42, 0xfa, 0xc3, 0x4e}, 
{0x08, 0x2e, 0xa1, 0x66, 0x28, 0xd9, 0x24, 0xb2, 0x76, 0x5b, 0xa2, 0x49, 0x6d, 0x8b, 0xd1, 0x25}, 
{0x72, 0xf8, 0xf6, 0x64, 0x86, 0x68, 0x98, 0x16, 0xd4, 0xa4, 0x5c, 0xcc, 0x5d, 0x65, 0xb6, 0x92}, 
{0x6c, 0x70, 0x48, 0x50, 0xfd, 0xed, 0xb9, 0xda, 0x5e, 0x15, 0x46, 0x57, 0xa7, 0x8d, 0x9d, 0x84}, 
{0x90, 0xd8, 0xab, 0x00, 0x8c, 0xbc, 0xd3, 0x0a, 0xf7, 0xe4, 0x58, 0x05, 0xb8, 0xb3, 0x45, 0x06},
{0xd0, 0x2c, 0x1e, 0x8f, 0xca, 0x3f, 0x0f, 0x02, 0xc1, 0xaf, 0xbd, 0x03, 0x01, 0x13, 0x8a, 0x6b}, 
{0x3a, 0x91, 0x11, 0x41, 0x4f, 0x67, 0xdc, 0xea, 0x97, 0xf2, 0xcf, 0xce, 0xf0, 0xb4, 0xe6, 0x73},
{0x96, 0xac, 0x74, 0x22, 0xe7, 0xad, 0x35, 0x85, 0xe2, 0xf9, 0x37, 0xe8, 0x1c, 0x75, 0xdf, 0x6e},
{0x47, 0xf1, 0x1a, 0x71, 0x1d, 0x29, 0xc5, 0x89, 0x6f, 0xb7, 0x62, 0x0e, 0xaa, 0x18, 0xbe, 0x1b}, 
{0xfc, 0x56, 0x3e, 0x4b, 0xc6, 0xd2, 0x79, 0x20, 0x9a, 0xdb, 0xc0, 0xfe, 0x78, 0xcd, 0x5a, 0xf4}, 
{0x1f, 0xdd, 0xa8, 0x33, 0x88, 0x07, 0xc7, 0x31, 0xb1, 0x12, 0x10, 0x59, 0x27, 0x80, 0xec, 0x5f}, 
{0x60, 0x51, 0x7f, 0xa9, 0x19, 0xb5, 0x4a, 0x0d, 0x2d, 0xe5, 0x7a, 0x9f, 0x93, 0xc9, 0x9c, 0xef}, 
{0xa0, 0xe0, 0x3b, 0x4d, 0xae, 0x2a, 0xf5, 0xb0, 0xc8, 0xeb, 0xbb, 0x3c, 0x83, 0x53, 0x99, 0x61}, 
{0x17, 0x2b, 0x04, 0x7e, 0xba, 0x77, 0xd6, 0x26, 0xe1, 0x69, 0x14, 0x63, 0x55, 0x21, 0x0c, 0x7d} 
};
// recon
unsigned char rcon[10][4] = {{0x01, 0x00, 0x00, 0x00},
                             {0x02, 0x00, 0x00, 0x00},
                             {0x04, 0x00, 0x00, 0x00},
                             {0x08, 0x00, 0x00, 0x00},
                             {0x10, 0x00, 0x00, 0x00},
                             {0x20, 0x00, 0x00, 0x00},
                             {0x40, 0x00, 0x00, 0x00},
                             {0x80, 0x00, 0x00, 0x00},
                             {0x1b, 0x00, 0x00, 0x00},
                             {0x36, 0x00, 0x00, 0x00}}; 


//freaky uncs
void KeyExpansion(unsigned char key[4*Nk], unsigned long w[Nr + 1][Nb] );
void g(unsigned long *word, int round);
void BytesToWord(unsigned char *bytes, unsigned long *word);
void WordToBytes(unsigned char *bytes, unsigned long *word);
void input_to_state(unsigned char state[4][Nb], char* input, int *offset);
void state_to_input(unsigned char state[4][Nb], char *input, int *offset);
void print_state(unsigned char state[4][Nb]);
void KeyToMatrix(unsigned char key[4*Nk],unsigned char Mkey[4][Nk]);
unsigned char SubByte(unsigned char byte);
void MixColumns(unsigned char Matrix[4][4]);
void AddRoundKey(unsigned char State[4][4], unsigned long w[Nr + 1][Nb], int round);
unsigned char Multiply(unsigned char x, unsigned char y);
unsigned char xtime(unsigned char x);
void encrypt_state(unsigned char state[4][4], unsigned long w[Nr + 1][Nb]);
void MatrixTranspose(unsigned char Matrix[4][4]);
unsigned char invSubByte(unsigned char byte);
void ShiftRows(unsigned char Matrix[4][4]);
void invShiftRows(unsigned char Matrix[4][4]);
void invMixColumns(unsigned char Matrix[4][4]);
void decrypt_state(unsigned char state[4][4], unsigned long w[Nr + 1][Nb]);




int main(void){
    unsigned char state[4][Nb];
    unsigned char key[16] = {0x00, 0x11, 0x22, 0x33,0x44, 0x55, 0x66, 0x77,0x88, 0x99
                                , 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff};
    
    unsigned long w[Nr + 1][Nb] = {};
    KeyExpansion(key, w);
    // input buffer
    unsigned char input[100] ;
    printf("enter some text: ");
    scanf("%[^\n]s", input);
    // unsigned char input[] = "hello world this is my attempt at creating the aes 128 bits encryption and decryption algorithm, hell yeah";
    
    int len = strlen(input);
    // printf("\n%s\n", input);
    int offset1 = 0;
    int offset2 = 0;
    printf("                                  -----ENCRYPTION------\n");
    for (int i = 0; i < (len / 16)+1; i++){

        input_to_state(state, input, &offset1); 
        // print_state(state);  
        encrypt_state(state, w);
        state_to_input(state, input, &offset2);
        // print_state(state);
        // print_state(state);
    }
    printf("%s\n", input);
    offset1 = 0;
    offset2 = 0;
    printf("\n                                  -----DECRYPTION------\n");
    for (int i = 0; i < (len / 16)+1; i++){

        input_to_state(state, input, &offset1);  
        decrypt_state(state, w);
        state_to_input(state, input, &offset2);
    }
    printf("%s\n\n", input);
        

    return 0;

}
// good
void KeyExpansion(unsigned char key[4*Nk], unsigned long w[Nr + 1][Nb] /*Nb words for every round */ ){
    unsigned char Mkey[4][4]={};
    KeyToMatrix(key, Mkey);
    // (Mkey);
    //init
    for(int i = 0; i<4 ; i++){
        BytesToWord(Mkey[i], &w[0][i]);
    }
    int h = 0;
     for (int i = 0; i < Nr; i++) {
        unsigned long gword = w[i][3];
        g(&gword, i);
        // printf("               ----------------gword%2d: %8X------------ \n", i, gword);
        // printf("%2d", i);
        for(int j = 0; j<4 ; j++) {
            if (j % 4 == 0){
                w[i+1][j] = w[i][j] ^ gword;
                
            } else {
                w[i+1][j] = w[i][j] ^ w[i+1][j-1];
            }
            // printf(" |w %2d: %8X |" , h++, w[i][j]);
        } 
        // printf("\n");
     }
    //  printf("10");
    //  for (int i = 4; i > 0; i--)
    //  {
    //      printf(" |w %d: %8X |" , h++, w[Nr ][Nb-i]);
    //  }
    //  printf("\n");
    

    //                     Debug successfull :)
    //  for (int i = 0; i < Nr+1; i++) {
    //     for(int j = 0; j<4 ; j++) {
    //         printf("| word %2d: %08x ", (i*4)+j, w[i][j]);
    //     }
    //     printf("|\n+-------------------+-------------------+-------------------+-------------------+\n");
    //  }
}
// good
void g(unsigned long *word, int round){
    // shift
    *word = (*word >> 8) | (*word << (sizeof(*word)*__CHAR_BIT__ - 8));
    // sub and like HAHAHAHA im lonely
    unsigned char bytes[4] = {};
    WordToBytes(bytes, word);
    for (int i = 0; i < 4; i++) {
        // sub
        bytes[i] = SubByte(bytes[i]);
        // rcon XOR
        bytes[i] = bytes[i] ^ rcon[round][i];
    }
    BytesToWord(bytes, word);
    
}
// good
unsigned char SubByte(unsigned char byte){
    unsigned char temp = byte << 4;
    return sbox[byte >> 4][temp >> 4];
}

unsigned char invSubByte(unsigned char byte){
    unsigned char temp = byte << 4;
    return rsbox[byte >> 4][temp >> 4];
}

void MixColumns(unsigned char Matrix[4][4]){
    MatrixTranspose(Matrix);
    for (int i = 0; i < 4; i++) {
        unsigned char a = Matrix[0][i];
        unsigned char b = Matrix[1][i];
        unsigned char c = Matrix[2][i];
        unsigned char d = Matrix[3][i];
        Matrix[0][i] = Multiply(a, 0x02) ^ Multiply(b, 0x03) ^ c ^ d;
        Matrix[1][i] = a ^ Multiply(b, 0x02) ^ Multiply(c, 0x03) ^ d;
        Matrix[2][i] = a ^ b ^ Multiply(c, 0x02) ^ Multiply(d, 0x03);
        Matrix[3][i] = Multiply(a, 0x03) ^ b ^ c ^ Multiply(d, 0x02);
    }
    MatrixTranspose(Matrix);
};

void invMixColumns(unsigned char Matrix[4][4]){
    MatrixTranspose(Matrix);
    for (int i = 0; i < 4; i++) {
        unsigned char a = Matrix[0][i];
        unsigned char b = Matrix[1][i];
        unsigned char c = Matrix[2][i];
        unsigned char d = Matrix[3][i];
        Matrix[0][i] = Multiply(a, 0x0e) ^ Multiply(b, 0x0b) ^ Multiply(c, 0x0d) ^ Multiply(d, 0x09);
        Matrix[1][i] = Multiply(a, 0x09) ^ Multiply(b, 0x0e) ^ Multiply(c, 0x0b) ^ Multiply(d, 0x0d);
        Matrix[2][i] = Multiply(a, 0x0d) ^ Multiply(b, 0x09) ^ Multiply(c, 0x0e) ^ Multiply(d, 0x0b);
        Matrix[3][i] = Multiply(a, 0x0b) ^ Multiply(b, 0x0d) ^ Multiply(c, 0x09) ^ Multiply(d, 0x0e);
    }
    MatrixTranspose(Matrix);
}

void ShiftRows(unsigned char Matrix[4][4]){
    unsigned long word;
    MatrixTranspose(Matrix);
    for (int i = 1; i < 4; i++) {
        BytesToWord(Matrix[i], &word);
        word = (word >> 8*i) | (word << ((sizeof(word)*__CHAR_BIT__) - (8*i)));
        WordToBytes(Matrix[i], &word);
    }
    MatrixTranspose(Matrix);
}

void invShiftRows(unsigned char Matrix[4][4]){
    MatrixTranspose(Matrix);
    unsigned long word;
    for (int i = 1; i < 4; i++) {
        BytesToWord(Matrix[i], &word);
        word = (word << 8*i) | (word >> ((sizeof(word)*__CHAR_BIT__) - (8*i)));
        WordToBytes(Matrix[i], &word);
    }
    MatrixTranspose(Matrix);
}

void AddRoundKey(unsigned char State[4][4], unsigned long w[Nr + 1][Nb], int round){
    // (State);
    unsigned long word;
    for (int i = 0; i < 4; i++) {
        BytesToWord(State[i], &word);
        word = word ^ w[round][i];
        WordToBytes(State[i], &word);
    }
    // (State);
};

unsigned char Multiply(unsigned char x, unsigned char y){
    switch (y) {
    case 0x02:
        x = xtime(x);
        break;
    case 0x03:
        x = (xtime(x)) ^ x;
        break;
    case 0x09:
        x = (xtime(xtime(xtime(x)))) ^ x;
        break;
    case 0x0b:
        x = (xtime(xtime(xtime(x)))) ^ xtime(x) ^ x;
        break;
    case 0x0d:
        x = (xtime(xtime(xtime(x)))) ^ xtime(xtime(x)) ^ x;
        break;
    case 0x0e:
        x = (xtime(xtime(xtime(x)))) ^ xtime(xtime(x)) ^ xtime(x);
        break;
    default:
        break;
    }
    return x;
}

void input_to_state(unsigned char state[4][Nb], char *input, int *offset){
    for(int i=0; i<4; i++){
        for(int j=0; j<4; j++){
            state[i][j] = input[(*offset)++];
        }
    }
}

void state_to_input(unsigned char state[4][Nb], char *input, int *offset){
    for(int i=0; i<4; i++){
        for(int j=0; j<4; j++){
            input[(*offset)++] = state[i][j];
        }
    }
}

void print_state(unsigned char state[4][Nb]){
    for(int i=0; i<4; i++){
        for(int j=0; j<Nb; j++){
            printf("%02X ",state[i][j]);
        }
    }
    printf("\n");
}
                                          
void BytesToWord(unsigned char *bytes, unsigned long *word){
    *word = bytes[0] | bytes[1] << 8 | (bytes[2] << 16) | bytes[3] << 24;
}

void WordToBytes(unsigned char *bytes, unsigned long *word){
    bytes[0] = *word ;
    bytes[1] = (*word >>  8) ;
    bytes[2] = (*word >> 16) ;
    bytes[3] = (*word >> 24) ;
}

void KeyToMatrix(unsigned char key[4*Nk],unsigned char Mkey[4][Nk]){
    for (int i = 0; i<4 ; i++){
        for (int j = 0; j<Nk ; j++){
            Mkey[i][j] = key[i*4+j];
        }
    }
}

void MatrixTranspose(unsigned char Matrix[4][4]) {
    unsigned char temp;
    for (int i = 0; i<4; i++){
        for (int j = i; j<4; j++){
            temp = Matrix[i][j];
            Matrix[i][j] = Matrix[j][i];
            Matrix[j][i] = temp;
        }
    }
}

unsigned char xtime(unsigned char x){
    // left shift, XOR with 0x1B if a7 is 1
    if ((x & 0x80)) {
        x = x << 1;
        x = x ^ 0x1b;
    } 
    // left shift only if a7 is 0
    else {
        x = x << 1;
    }
    return x;
}

void encrypt_state(unsigned char state[4][4], unsigned long w[Nr + 1][Nb]){
    AddRoundKey(state, w, 0);
    // print_state(state);
    for (int i = 1; i < Nr+1; i++) {
        // printf("state %2d: | ", h++);
        // print_state(state);
        // printf("|\n");

        
        // sub bytes 
        
        // printf("state %3d: | ", h++);
        for (int j = 0; j < 4; j++) {
            
            for (int k = 0; k < 4; k++) {
                state[j][k] = SubByte(state[j][k]);
                // printf("%02x", state[j][k]);
                
            }
            
        }
        // printf("|\n");

        // shift rows
        ShiftRows(state);
        

        //Mix Colums
        if (i != Nr) {
            MixColumns(state);
        }
        // XOR round Key
        AddRoundKey(state, w, i);
    }

}

void decrypt_state(unsigned char state[4][4], unsigned long w[Nr + 1][Nb]){
    AddRoundKey(state, w, Nr);
    for (int i = Nr-1 ; i > -1; i--) {

        // inverse shift rows
        invShiftRows(state);

        // inverse sub bytes 
        for (int j = 0; j < 4; j++) {
            for (int k = 0; k < 4; k++) {
                state[j][k] = invSubByte(state[j][k]);
            }
        }

        // XOR round Key
        AddRoundKey(state, w, i);

        // inverse Mix
        if (i != 0) {
            invMixColumns(state);
        }
    }
}

