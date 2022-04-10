#include "bitfieldstreamer_array.h"

#include <stdio.h>
#include <assert.h>
#include <stddef.h>
#include <string.h>
#include <math.h>

#define BYTE_SIZE 8

typedef enum BITFIELDSTREAM_RESULT RESULT;

RESULT validate_bitfieldstream_data(
    struct bit_field_data *const bfd)
{
    RESULT result = OK;
    if (bfd->data == NULL)
    {
        result = ERROR;
    }
    if (result == OK)
    {
        if (bfd->bit_size == 0)
        {
            result = ERROR;
        }
    }
    return result;
}

RESULT write_bitfieldstream_data(
    struct bitfieldstream *const bfs,
    struct bit_field_data *const bfd)
{
    RESULT result = ERROR;
    result = write_bitfieldstream(bfs, bfd->bit_size, bfd->data);
    return result;
}

RESULT read_bitfieldstream_data(
    struct bitfieldstream *const bfs,
    struct bit_field_data *const bfd)
{
    RESULT result = ERROR;
    result = read_bitfieldstream(bfs, bfd->bit_size, bfd->data);
    return result;
}

/* Due to much of the logic shared except the WRITE/READ call
 * it has been resolved with a function pointer to the
 * appropiated call.
 */

RESULT process_bitfieldstream_data_array(
    struct bitfieldstream *const bfs,
    struct bit_field_data_array const *const bfda,
    RESULT (*process)(
        struct bitfieldstream *const bfs,
        struct bit_field_data *const bfd))
{
    RESULT result = OK;
    struct bit_field_data *current_data;
    unsigned int i;
/* #define DEBUG_LOOP
 */
#ifdef DEBUG_LOOP
    unsigned int j, COPY_SIZE;
#endif
    if (bfda->size > 0)
    {
        current_data = bfda->bitfields;
        for (
            i = 0;
            i < bfda->size && result == OK;
            i++, current_data++)
        {
            assert(current_data->data!=NULL);
#ifdef DEBUG_LOOP
            /* To debug temporarily */
            COPY_SIZE = (int)floor((current_data->bit_size-1) / BYTE_SIZE) + 1;
            printf("Iter %d, bits %d, size %d, data:", i, 
                current_data->bit_size, COPY_SIZE);
            for (j = 0; j < COPY_SIZE; j++)
            {
                printf(" %p %d", &current_data->data[j], current_data->data[j]);
            }
            printf("\n");
#endif
            result = (*process)(bfs, current_data);
#ifdef DEBUG_LOOP
            /* To debug temporarily */
            COPY_SIZE = (int)floor((current_data->bit_size-1) / BYTE_SIZE) + 1;
            printf("Iter %d, bits %d, size %d, data:", i, 
                current_data->bit_size, COPY_SIZE);
            for (j = 0; j < COPY_SIZE; j++)
            {
                printf(" %p %d", &current_data->data[j], current_data->data[j]);
            }
            printf("\n");
#endif
        }
    }
    else
    {
        /* Error bad formatted bit_field_data_array */
        result = ERROR;
    }
    return result;
}

RESULT write_bitfieldstream_data_array(
    struct bitfieldstream *const bfs,
    struct bit_field_data_array const *const bfda)
{
    RESULT result = ERROR;
    result = process_bitfieldstream_data_array(bfs, bfda,
        write_bitfieldstream_data);
    return result;
}

RESULT read_bitfieldstream_data_array(
    struct bitfieldstream *const bfs,
    struct bit_field_data_array *const bfda)
{
    RESULT result = ERROR;
    result = process_bitfieldstream_data_array(bfs, bfda,
        read_bitfieldstream_data);
    return result;
}

RESULT copy_bit_field_data(
    struct bit_field_data *const source,
    struct bit_field_data *const dest,
    unsigned int BIT_SIZE)
{
    int const COPY_SIZE = (int)floor(BIT_SIZE / BYTE_SIZE) + 1;
    RESULT result = OK;
    result = validate_bitfieldstream_data(source);
    result = validate_bitfieldstream_data(dest);
    if (result == OK)
    {
        if (source->bit_size == 0 || dest->bit_size == 0)
        {
            result = ERROR;
        }
    }
    if (result == OK)
    {
        memcpy(dest->data, source->data, COPY_SIZE);
    }
    return result;
}

/* Clean the contents of the struct for reuse */
RESULT clean_bit_field_data(
    struct bit_field_data *const bfd, int const value)
{
    RESULT result = OK;
    int const COPY_SIZE = (int)floor(bfd->bit_size / BYTE_SIZE) + 1;
    result = validate_bitfieldstream_data(bfd);
    if (result == OK)
    {
        if (bfd->bit_size > 0)
        {
            memset(bfd->data, value, COPY_SIZE);
        }
    }
    return result;
}

/* Clean the contents of the array for reuse */
void clean_bit_field_data_array(struct bit_field_data_array *const bfda)
{
    unsigned int i = 0;
    struct bit_field_data *bfd_p = bfda->bitfields;
    for (
        i = 0;
        i < bfda->size;
        i++, bfd_p++)
    {
        clean_bit_field_data(bfd_p, 0);
    }
}

RESULT set_bit_field_data(struct bit_field_data *const bfd,
                          unsigned int bit_size,
                          WORD_TYPE *const data)
{
    RESULT result = ERROR;
    if (data != NULL)
    {
        result = OK;
    }
    if (result == OK)
    {
        if (bit_size == 0)
        {
            result = ERROR;
        }
    }
    if (result == OK)
    {
        bfd->bit_size = bit_size;
        bfd->data = data;
        result = OK;
    }
    return result;
}

RESULT init_bit_field_data_array(struct bit_field_data_array *const bfda,
                                 unsigned int AMOUNT,
                                 struct bit_field_data *const bfd_a)
{
    RESULT result = OK;
    if (AMOUNT <= 0)
    {
        result = ERROR;
    }
    if (result == OK)
    {
        if (bfd_a == NULL)
        {
            result = ERROR;
        }
    }
    if (result == OK)
    {
        if (bfda == NULL)
        {
            result = ERROR;
        }
    }
    if (result == OK)
    {
        bfda->size = AMOUNT;
        bfda->bitfields = bfd_a;
    }
    return result;
}

/* Copy data to BIT_FIELD_DATA */
RESULT copy_to_bit_field_data(
    struct bit_field_data *const bfd,
    unsigned int BIT_SIZE,
    WORD_TYPE *const data)
{
    RESULT result = OK;
    struct bit_field_data other = {0};
    result = set_bit_field_data(&other, BIT_SIZE, data);
    if (result == OK)
    {
        result = copy_bit_field_data(&other, bfd, BIT_SIZE);
    }
    return result;
}

/* Copy data from BIT_FIELD_DATA */
RESULT copy_from_bit_field_data(
    struct bit_field_data *const bfd,
    unsigned int BIT_SIZE,
    WORD_TYPE *const data)
{
    RESULT result = OK;
    struct bit_field_data other = {0};
    result = set_bit_field_data(&other, BIT_SIZE, data);
    if (result == OK)
    {
        copy_bit_field_data(bfd, &other, BIT_SIZE);
    }
    return result;
}