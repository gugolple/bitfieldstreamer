#include <stdio.h>
#include <string.h>
#include "main.h"
#include "bitfieldstreamer.h"

int main(int argc, char** argv)
{
    return procesado(argc,argv);
}

struct prueba_fields
{
    unsigned char val1    :3;
    unsigned char val2    :2;
    unsigned char val3    :3;
    unsigned int  val4    :12;
    unsigned int  val5    :8;
    unsigned int  val6    :12; 
};

void print_by_char_hex(WORD_TYPE const val)
{
    printf("0x%02x\n", val);
}

    void print_buffer(int const size, WORD_TYPE const * const buffer)
{
    WORD_TYPE const * buff_itr = buffer;
    int i = 0;
    printf("\n");
    printf("Buffer\n");
    for(i=0;i<size;i++)
    {
        print_by_char_hex(*buff_itr++);
    }
}

int procesado(int argc, char** argv)
{
    const int BUFFER_SIZE = 5;
    WORD_TYPE buffer[BUFFER_SIZE];
    memset(buffer,0x00,sizeof(buffer));
    struct bitfieldstream bfs,*bfs_p;
    struct prueba_fields pf = {
        .val1 = 7,
        .val2 = 0,
        .val3 = 7,
        .val4 = 3900,
        .val5 = 195,
        .val6 = 3135
    };
    int i;
    unsigned int temporary;
    printf("Argument list\n");
    for(i=0;i<argc;i++)
    {
        printf("%s\n",argv[i]);
    }
    printf("Argument list end\n");
    bfs = (struct bitfieldstream) {.begin = NULL, .bit_size = 0};
    bfs_p = &bfs;
    init_bitfieldstream(bfs_p,BUFFER_SIZE,buffer);
    printf("Prueba\n");
    printf("Inicializado %d\n",bfs_p->bit_size);
    print_buffer(BUFFER_SIZE, buffer);
    write_word_bitfieldstream(bfs_p,3,pf.val1);
    print_buffer(BUFFER_SIZE, buffer);
    write_word_bitfieldstream(bfs_p,2,pf.val2);
    print_buffer(BUFFER_SIZE, buffer);
    write_word_bitfieldstream(bfs_p,3,pf.val3);
    print_buffer(BUFFER_SIZE, buffer);
    temporary = pf.val4;
    write_bitfieldstream(bfs_p,12,(WORD_TYPE*)&temporary);
    print_buffer(BUFFER_SIZE, buffer);
    temporary = pf.val6;
    write_bitfieldstream(bfs_p,12,(WORD_TYPE*)&temporary);
    print_buffer(BUFFER_SIZE, buffer);
    temporary = pf.val5;
    write_bitfieldstream(bfs_p,8,(WORD_TYPE*)&temporary);
    print_buffer(BUFFER_SIZE, buffer);
    return 0;
}