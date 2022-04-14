#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "main.h"
#include "bitfieldstreamer.h"
#include "bitfieldstreamer_array.h"

int main(int argc, char **argv)
{
    return procesado(argc, argv);
}

#define SIZE_VAL0 1
#define SIZE_VAL1 3
#define SIZE_VAL2 2
#define SIZE_VAL3 3
#define SIZE_VAL4 12
#define SIZE_VAL5 8
#define SIZE_VAL6 11

#define BUFFER_SIZE 5

const unsigned char PRUEBA_FIELDS_BITS[] = {
    SIZE_VAL0,
    SIZE_VAL1,
    SIZE_VAL2,
    SIZE_VAL3,
    SIZE_VAL4,
    SIZE_VAL5,
    SIZE_VAL6};

struct prueba_fields
{
    unsigned char val0;
    unsigned char val1;
    unsigned char val2;
    unsigned char val3;
    unsigned short val4;
    unsigned short val5;
    unsigned short val6;
};

int prueba_fields_assert(
    struct prueba_fields const *const s1,
    struct prueba_fields const *const s2)
{
    int errors = 0;
    printf("\n");
    assert(s1->val0 == s2->val0);
    assert(s1->val1 == s2->val1);
    assert(s1->val2 == s2->val2);
    assert(s1->val3 == s2->val3);
    assert(s1->val4 == s2->val4);
    assert(s1->val5 == s2->val5);
    assert(s1->val6 == s2->val6);
    if (s1->val0 != s2->val0)
    {
        printf("val0 differ %d %d\n", s1->val0, s2->val0);
        errors++;
    }
    if (s1->val1 != s2->val1)
    {
        printf("val1 differ %d %d\n", s1->val1, s2->val1);
        errors++;
    }
    if (s1->val2 != s2->val2)
    {
        printf("val2 differ %d %d\n", s1->val2, s2->val2);
        errors++;
    }
    if (s1->val3 != s2->val3)
    {
        printf("val3 differ %d %d\n", s1->val3, s2->val3);
        errors++;
    }
    if (s1->val4 != s2->val4)
    {
        printf("val4 differ %d %d\n", s1->val4, s2->val4);
        errors++;
    }
    if (s1->val5 != s2->val5)
    {
        printf("val5 differ %d %d\n", s1->val5, s2->val5);
        errors++;
    }
    if (s1->val6 != s2->val6)
    {
        printf("val6 differ %d %d\n", s1->val6, s2->val6);
        errors++;
    }
    if (errors == 0)
    {
        printf("Equal Structs\n");
    }
    return errors;
}

void print_struct_values(struct prueba_fields const *const pf)
{
    printf("\n");
    printf("Struct Values\n");
    printf("SV 0 Value: %d\n", pf->val0);
    printf("SV 1 Value: %d\n", pf->val1);
    printf("SV 2 Value: %d\n", pf->val2);
    printf("SV 3 Value: %d\n", pf->val3);
    printf("SV 4 Value: %d\n", pf->val4);
    printf("SV 5 Value: %d\n", pf->val5);
    printf("SV 6 Value: %d\n", pf->val6);
}

void print_by_char_hex(WORD_TYPE const val)
{
    printf("0x%02x\n", val);
}

void print_buffer(int const size, WORD_TYPE const *const buffer)
{
    WORD_TYPE const *buff_itr = buffer;
    int i = 0;
    printf("\n");
    printf("Buffer\n");
    for (i = 0; i < size; i++)
    {
        print_by_char_hex(*buff_itr++);
    }
}

void bitfieldstream_write_bitfieldvalues(
    struct bitfieldstream *const bfs_p,
    struct prueba_fields const *const pf)
{
    unsigned int temporary;
    print_buffer(BUFFER_SIZE, bfs_p->begin);
    write_word_bitfieldstream(bfs_p, SIZE_VAL0, pf->val0);
    print_buffer(BUFFER_SIZE, bfs_p->begin);
    write_word_bitfieldstream(bfs_p, SIZE_VAL1, pf->val1);
    print_buffer(BUFFER_SIZE, bfs_p->begin);
    write_word_bitfieldstream(bfs_p, SIZE_VAL2, pf->val2);
    print_buffer(BUFFER_SIZE, bfs_p->begin);
    write_word_bitfieldstream(bfs_p, SIZE_VAL3, pf->val3);
    print_buffer(BUFFER_SIZE, bfs_p->begin);
    temporary = pf->val4;
    write_bitfieldstream(bfs_p, SIZE_VAL4, (WORD_TYPE *)&temporary);
    print_buffer(BUFFER_SIZE, bfs_p->begin);
    temporary = pf->val5;
    write_bitfieldstream(bfs_p, SIZE_VAL5, (WORD_TYPE *)&temporary);
    print_buffer(BUFFER_SIZE, bfs_p->begin);
    temporary = pf->val6;
    write_bitfieldstream(bfs_p, SIZE_VAL6, (WORD_TYPE *)&temporary);
    print_buffer(BUFFER_SIZE, bfs_p->begin);
}

void bitfieldstream_read_bitfieldvalues(
    struct bitfieldstream *const bfsr_p,
    struct prueba_fields *const pf)
{
    unsigned int temporary;
    temporary = 0;
    read_bitfieldstream(
        bfsr_p,
        SIZE_VAL0,
        (unsigned char *)&temporary);
    pf->val0 = temporary;
    temporary = 0;
    read_bitfieldstream(
        bfsr_p,
        SIZE_VAL1,
        (unsigned char *)&temporary);
    pf->val1 = temporary;
    temporary = 0;
    read_bitfieldstream(
        bfsr_p,
        SIZE_VAL2,
        (unsigned char *)&temporary);
    pf->val2 = temporary;
    temporary = 0;
    read_bitfieldstream(
        bfsr_p,
        SIZE_VAL3,
        (unsigned char *)&temporary);
    pf->val3 = temporary;
    temporary = 0;
    read_bitfieldstream(
        bfsr_p,
        SIZE_VAL4,
        (unsigned char *)&temporary);
    pf->val4 = temporary;
    temporary = 0;
    read_bitfieldstream(
        bfsr_p,
        SIZE_VAL5,
        (unsigned char *)&temporary);
    pf->val5 = temporary;
    temporary = 0;
    read_bitfieldstream(
        bfsr_p,
        SIZE_VAL6,
        (unsigned char *)&temporary);
    pf->val6 = temporary;
}

void prueba_basica()
{
    enum BITFIELDSTREAM_RESULT result = OK;
    WORD_TYPE buffer[BUFFER_SIZE];
    struct bitfieldstream bfs, *bfs_p;
    struct bitfieldstream bfsr, *bfsr_p;
    struct prueba_fields pf = {
        .val0 = 1,
        .val1 = 6,
        .val2 = 0,
        .val3 = 7,
        .val4 = 3900,
        .val5 = 195,
        .val6 = 330};
    struct prueba_fields pf_read;
    memset(buffer, 0x00, sizeof(buffer));
    bfs = (struct bitfieldstream){0};
    bfs_p = &bfs;
    result = init_bitfieldstream(bfs_p, BUFFER_SIZE, buffer);
    printf("RESULT INIT %d\n", result);
    bfsr = (struct bitfieldstream){0};
    bfsr_p = &bfsr;
    init_bitfieldstream_notclean(bfsr_p, BUFFER_SIZE, buffer);
    printf("Inicializado %d\n", bfs_p->bit_size);

    bitfieldstream_write_bitfieldvalues(bfs_p, &pf);
    bitfieldstream_read_bitfieldvalues(bfsr_p, &pf_read);

    print_struct_values(&pf);
    print_struct_values(&pf_read);

    prueba_fields_assert(&pf, &pf_read);
}

void set_bfda_pf(struct bit_field_data *bfd,
    struct prueba_fields * pf)
{
    set_bit_field_data(&bfd[0], SIZE_VAL0, &pf->val0);
    set_bit_field_data(&bfd[1], SIZE_VAL1, &pf->val1);
    set_bit_field_data(&bfd[2], SIZE_VAL2, &pf->val2);
    set_bit_field_data(&bfd[3], SIZE_VAL3, &pf->val3);
    set_bit_field_data(&bfd[4], SIZE_VAL4, (WORD_TYPE*)&pf->val4);
    set_bit_field_data(&bfd[5], SIZE_VAL5, (WORD_TYPE*)&pf->val5);
    set_bit_field_data(&bfd[6], SIZE_VAL6, (WORD_TYPE*)&pf->val6);
}

void check_values_pf(struct prueba_fields const * pfo,
    struct prueba_fields const * pfn)
{
    int errors = 0;
    int total_errors = 0;
    errors = pfo->val0 == pfn->val0;
    total_errors += !errors;
    printf("Valor Leido 0 %d %d %d\n",pfn->val0,pfo->val0,errors);
    errors = pfo->val1 == pfn->val1;
    total_errors += !errors;
    printf("Valor Leido 1 %d %d %d\n",pfn->val1,pfo->val1,errors);
    errors = pfo->val2 == pfn->val2;
    total_errors += !errors;
    printf("Valor Leido 2 %d %d %d\n",pfn->val2,pfo->val2,errors);
    errors = pfo->val3 == pfn->val3;
    total_errors += !errors;
    printf("Valor Leido 3 %d %d %d\n",pfn->val3,pfo->val3,errors);
    errors = pfo->val4 == pfn->val4;
    total_errors += !errors;
    printf("Valor Leido 4 %d %d %d\n",pfn->val4,pfo->val4,errors);
    errors = pfo->val5 == pfn->val5;
    total_errors += !errors;
    printf("Valor Leido 5 %d %d %d\n",pfn->val5,pfo->val5,errors);
    errors = pfo->val6 == pfn->val6;
    total_errors += !errors;
    printf("Valor Leido 6 %d %d %d\n",pfn->val6,pfo->val6,errors);
    assert(total_errors==0);
}

void prueba_data_array()
{
#define BUFFER_SIZE 5
#define AMOUNT_FIELDS 7
#define MAX_WORDS 4

    WORD_TYPE buffer[BUFFER_SIZE] = {0};

    struct prueba_fields pf = {
        .val0 = 1,
        .val1 = 6,
        .val2 = 0,
        .val3 = 7,
        .val4 = 3900,
        .val5 = 195,
        .val6 = 330};
    
    struct prueba_fields pfr = {0};

    struct bit_field_data bfd[AMOUNT_FIELDS] = {0};
    struct bit_field_data bfdr[AMOUNT_FIELDS] = {0};

    struct bit_field_data_array bfda =
        {.size = AMOUNT_FIELDS, .bitfields = bfd};
    struct bit_field_data_array bfdar =
        {.size = AMOUNT_FIELDS, .bitfields = bfdr};

    struct bitfieldstream bfs = {0};
    struct bitfieldstream bfsr = {0};

    printf("\n");
    printf("Advanced copy\n");

    set_bfda_pf(bfd,&pf);
    set_bfda_pf(bfdr,&pfr);
    printf("Origins %p %p\n",&pf,&pfr);

    init_bitfieldstream(&bfs, BUFFER_SIZE, buffer);
    init_bitfieldstream(&bfsr, BUFFER_SIZE, buffer);

    init_bit_field_data_array(&bfda, AMOUNT_FIELDS, bfd);
    init_bit_field_data_array(&bfdar, AMOUNT_FIELDS, bfdr);

    write_bitfieldstream_data_array(&bfs, &bfda);
    print_buffer(BUFFER_SIZE, buffer);

    printf("VALUES %p %d %d %d\n",bfs.begin,bfs.bit_size,bfs.current_bit,
        bfs.current_word);
    printf("VALUES %p %d %d %d\n",bfsr.begin,bfsr.bit_size,bfsr.current_bit,
        bfsr.current_word);

    read_bitfieldstream_data_array(&bfsr, &bfdar);
    printf("\nValues Read\n");

    check_values_pf(&pf,&pfr);
#undef BUFFER_SIZE
#undef AMOUNT_FIELDS
#undef MAX_WORDS
}

int procesado(int argc __attribute__((unused)),
              char **argv __attribute__((unused)))
{
    prueba_basica();
    prueba_data_array();
    return 0;
}