#include "bitfieldstreamer.h"
#include <stdio.h>
#include <assert.h>
#include <stddef.h>
#include <string.h>
#include <math.h>

typedef enum BITFIELDSTREAM_RESULT RESULT;

/* Simple and quick MIN function of 2 values */
int min(int const val1, int const val2)
{
    const int res = val1 > val2 ? val2 : val1;
    return res;
}

/* Checks if the BITFIELDSTREAM is EMPTY
 */
RESULT assert_bitfieldstream_empty(struct bitfieldstream const *const bfs)
{
    RESULT result = OK;
    if(bfs->begin != NULL)
    {
        result = ERROR;
    }
    if(bfs->bit_size != 0)
    {
        result = ERROR;
    }
    if(bfs->current_bit != 0)
    {
        result = ERROR;
    }
    if(bfs->current_word != 0)
    {
        result = ERROR;
    }
    return result;
}

/* Checks if the BITFIELDSTREAM has been initialized
 */
RESULT assert_bitfieldstream_valid(
    struct bitfieldstream const *const bfs)
{
    RESULT result = OK;
    /* Warn about possible errors */
    if(bfs->begin == NULL)
    {
        result = ERROR;
    }
    if(bfs->bit_size <= 0)
    {
        result = ERROR;
    }
    if(bfs->bit_size <= (bfs->current_word * WORD_SIZE))
    {
        result = ERROR;
    }
    if(bfs->current_bit > WORD_SIZE)
    {
        result = ERROR;
    }
    return result;
}

RESULT reset_bitfieldstream(
    struct bitfieldstream *const bfs)
{
    RESULT result = OK;
    result = assert_bitfieldstream_valid(bfs);
    if(result == OK)
    {
        bfs->current_bit=0;
        bfs->current_word=0;
    }
    return result;

}

/* Calculates the TOTAL amount of available bits*/
int remaining_bits(struct bitfieldstream const *const bfs)
{
    return bfs->bit_size - bfs->current_word * WORD_SIZE - bfs->current_bit;
}

/* Calculates the amount of bits still available in the WORD */
int remaining_word_bits(struct bitfieldstream const *const bfs)
{
    return WORD_SIZE - bfs->current_bit;
}

/* Checks if there is enough space in the BITFIELDSTREAM
 * to READ/WRITE the amount of bits desired
 */
RESULT check_operation_allowed(
    struct bitfieldstream const *const bfs,
    int const bit_count)
{
    RESULT result = ERROR;
    /* Ensure proper working */
    int const REMAINING_BITS = remaining_bits(bfs);
    if (REMAINING_BITS >= bit_count)
    {
        result = OK;
    }
    return result;
}

/* Create a mask at the desired position with the size specified. */
WORD_TYPE generate_mask(unsigned int const size, unsigned int const start)
{
    unsigned int i;
    WORD_TYPE mask = 0;
    /* Allowed within the space */
    assert(size <= WORD_SIZE);
    assert(start <= WORD_SIZE);
    assert((start + size) <= WORD_SIZE);
    /* Set the required amount of bits for masking */
    for (i = 0; i < size; i++)
    {
        mask <<= 1;
        mask |= 1;
    }
    /* Shift them into position */
    for (i = 0; i < start; i++)
    {
        mask <<= 1;
    }
    return mask;
}

void init_set(
    struct bitfieldstream *const bfs,
    int const buffer_size_bits,
    WORD_TYPE *buffer)
{
    bfs->begin = buffer;
    bfs->bit_size = buffer_size_bits;
    bfs->current_bit = 0;
    bfs->current_word = 0;
}

RESULT init_validate(
    struct bitfieldstream *const bfs,
    int const buffer_size_bits,
    WORD_TYPE *buffer)
{
    RESULT result = OK;
    if(result == OK)
    {
        if(buffer_size_bits <= 0)
        {
            result = ERROR;
        }
    }
    if(result == OK)
    {
        if(buffer == NULL)
        {
            result = ERROR;
        }
    }
    if(result == OK)
    {
        init_set(bfs,buffer_size_bits,buffer);
    }
    return result;
}

RESULT init_assert(
    struct bitfieldstream *const bfs,
    int const buffer_size_bits,
    WORD_TYPE *buffer)
{
    RESULT result = OK;
    result = assert_bitfieldstream_empty(bfs);
    if(result == OK)
    {
        result = init_validate(bfs, buffer_size_bits, buffer);
    }
    return result;
}

/* This init WILL CHECK if the struct has been
 * initialized to 0, otherwise it will FAIL.
 * BUFFER_SIZE is an amount of WORD_SIZE.
 */
RESULT init_bitfieldstream(
    struct bitfieldstream *const bfs,
    int const buffer_size,
    WORD_TYPE *buffer)
{
    RESULT result = OK;
    int const bit_size = buffer_size * WORD_SIZE;
    result = init_assert(bfs, bit_size, buffer);
#if defined(INIT_ASSERT)
    assert(result == OK);
#endif
    return result;
}

/* This version WILL NOT CHECK the contents of
 * the struct
 */
RESULT init_bitfieldstream_notclean(
    struct bitfieldstream *const bfs,
    int const buffer_size,
    WORD_TYPE *buffer)
{
    RESULT result = OK;
    int const bit_size = buffer_size * WORD_SIZE;
    result = init_validate(bfs, bit_size, buffer);
#if defined(INIT_ASSERT)
    assert(result == OK);
#endif
    return result;
}

/* Advance the pointers AND check correctness */
/* This version WILL FAIL if you advance more than
 * to complete the current WORD_SIZE
 */
void advance_bits_bitfieldstream(
    struct bitfieldstream *const source,
    unsigned int const bit_count)
{
    unsigned int new_current_bit = (source->current_bit + bit_count);
    unsigned int new_current_word = source->current_word;
    assert(new_current_bit <= WORD_SIZE);
    if (new_current_bit == WORD_SIZE)
    {
        new_current_bit = 0;
        new_current_word += 1;
    }
    assert(new_current_word <= (source->bit_size / WORD_SIZE));
    source->current_bit = new_current_bit;
    source->current_word = new_current_word;
}

/* Intended to ONLY be called from memory_copy_bitfieldstream
 * and NO OTHER place. It will not check for integrity of data
 * because it is done in the other function.
 */
RESULT memory_copy_word_bitfieldstream(
    struct bitfieldstream *const source,
    struct bitfieldstream *const dest,
    int const bit_count)
{
    RESULT result = ERROR;
    WORD_TYPE mask, temporal_value;
    int bit_shift_amount;

    assert(bit_count > 0); /* Insure valid amount */

    /* Could be argued to only be generated when required,
     * but it is expected to be generated in most cases
     */
    if (bit_count != WORD_SIZE)
    {
        mask = generate_mask(bit_count, source->current_bit);
    }
    else
    {
        mask = ~0;
    }
    temporal_value =
        source->begin[source->current_word] & mask;

    if (source->current_bit != dest->current_bit)
    {
        /* We have to move the value to lower position */
        if (source->current_bit > dest->current_bit)
        {
            bit_shift_amount = source->current_bit - dest->current_bit;
            temporal_value >>= bit_shift_amount;
        }
        else
        {
            bit_shift_amount = dest->current_bit - source->current_bit;
            temporal_value <<= bit_shift_amount;
        }
    }
    dest->begin[dest->current_word] |= temporal_value;
    result = OK;
    return result;
}

/* Called from memory_copy_bitfieldstream,
 * handles the main logic part of the process
 */
void memory_copy_bitfieldstream_logic(
    struct bitfieldstream *const source,
    struct bitfieldstream *const dest,
    int const bit_count)
{
    int remaining_source, remaining_dest;
    int remaining_bits_count;
    int amount_bits;
    remaining_bits_count = bit_count;

    /* The loop will be a copy with size of the LEAST
     * bits available of both streams to complete the
     * WORD_SIZE.
     */
    while (remaining_bits_count > 0)
    {
        remaining_source = remaining_word_bits(source);
        remaining_dest = remaining_word_bits(dest);

        /* The least of the two available */
        amount_bits = min(remaining_source, remaining_dest);
        /* The least of the available and remaining */
        amount_bits = min(amount_bits, remaining_bits_count);
        /* Force that is less than a WORD_SIZE */
        amount_bits = min(amount_bits, WORD_SIZE);

        assert(amount_bits > 0); /* Insure valid amount */ /* DEBUG ONLY */
        memory_copy_word_bitfieldstream(source, dest, amount_bits);

        /* Advance the counters */
        advance_bits_bitfieldstream(source, amount_bits);
        advance_bits_bitfieldstream(dest, amount_bits);
        remaining_bits_count -= amount_bits;
    }
}

/* Callpoint of a memory copy, it will loop
 * all of the required times doing the proper copy
 * of each word until satisfying the bit_count
 */
RESULT memory_copy_bitfieldstream(
    struct bitfieldstream *const source,
    struct bitfieldstream *const dest,
    int const bit_count)
{
    RESULT result = ERROR;
    RESULT source_allowed = ERROR;
    RESULT dest_allowed = ERROR;

    /* Insure valid streams */
    result = assert_bitfieldstream_valid(source);
    if(result == OK)
    {
        result = assert_bitfieldstream_valid(dest);
    }
    if(result == OK)
    {
        if(!(bit_count > 0))
        {
            result = ERROR;
        }
    }

    /* Inicialize values */
    source_allowed = check_operation_allowed(source, bit_count);
    dest_allowed = check_operation_allowed(dest, bit_count);

    /* BOTH BITFIELDSTREAMS MUST have enough data to complete
     * the copy.
     */
    if (result == OK && source_allowed == OK && dest_allowed == OK)
    {
        memory_copy_bitfieldstream_logic(source, dest, bit_count);
        result = OK;
    }
#ifndef NDEBUG
    else
    {
        fprintf(stderr, "Operation not allowed:\n");
        if (source_allowed == ERROR)
        {
            fprintf(stderr, "\tSOURCE not large enough\n");
        }
        if (dest_allowed == ERROR)
        {
            fprintf(stderr, "\tDESTINY not large enough\n");
        }
    }
#endif
    return result;
}

RESULT write_bitfieldstream(
    struct bitfieldstream *const bfs,
    int const bit_count,
    WORD_TYPE *buffer)
{
    RESULT result = ERROR;
    struct bitfieldstream local_bfs;
    struct bitfieldstream *const local_bfs_p = &local_bfs;

    /* Initialize local structure */
    local_bfs = (struct bitfieldstream){0};
    result = init_assert(local_bfs_p, bit_count, buffer);

    if(result == OK)
    {
        result = memory_copy_bitfieldstream(local_bfs_p, bfs, bit_count);
    }
    return result;
}

RESULT write_word_bitfieldstream(
    struct bitfieldstream *const bfs,
    int const bit_count,
    WORD_TYPE value)
{
    RESULT result = ERROR;
    assert(bit_count <= WORD_SIZE);
    int const COUNT = 2;
    WORD_TYPE buffer[COUNT];
    buffer[0] = value;
    result = write_bitfieldstream(bfs, bit_count, buffer);
    return result;
}

RESULT read_bitfieldstream(
    struct bitfieldstream *const bfs,
    int const bit_count,
    WORD_TYPE *buffer)
{
    RESULT result = ERROR;
    struct bitfieldstream local_bfs;
    struct bitfieldstream *const local_bfs_p = &local_bfs;

    /* Initialize local structure */
    local_bfs = (struct bitfieldstream){0};
    result = init_assert(local_bfs_p, bit_count, buffer);

    if(result == OK)
    {
        result = memory_copy_bitfieldstream(bfs, local_bfs_p, bit_count);
    }
    return result;
}

RESULT validate_bitfieldstream_data(
    struct bit_field_data *const bfd
)
{
    RESULT result = OK;
    if(bfd->data == NULL)
    {
        result = ERROR;
    }
    if(result == OK)
    {
        if(bfd->bit_size == 0)
        {
            result = ERROR;
        }
    }
    return result;
}

RESULT write_bitfieldstream_data(
    struct bitfieldstream *const bfs,
    struct bit_field_data *const bfd
    )
{
    RESULT result = ERROR;
    result = write_bitfieldstream(bfs,bfd->bit_size,bfd->data);
    return result;
}

RESULT read_bitfieldstream_data(
    struct bitfieldstream *const bfs,
    struct bit_field_data* const bfd)
{
    RESULT result = ERROR;
    result = read_bitfieldstream(bfs,bfd->bit_size,bfd->data);
    return result;
}

/* Due to much of the logic shared except the WRITE/READ call
 * it has been resolved with a function pointer to the
 * appropiated call.
 */

RESULT process_bitfieldstream_data_array(
    struct bitfieldstream *const bfs,
    struct bit_field_data_array const * const bfda,
    RESULT (*process)(
        struct bitfieldstream *const bfs,
        struct bit_field_data *const bfd
    )
)
{
    RESULT result = OK;
    struct bit_field_data *current_data;
    unsigned int i;
#define DEBUG_LOOP
#undef DEBUG_LOOP
#ifdef DEBUG_LOOP
    unsigned int j,BYTE_SIZE;
#endif
    if(bfda->size>0)
    {
        current_data = bfda->bitfields;
        for(
            i=0;
            i<bfda->size && result == OK;
            i++,current_data++)
        {
#ifdef DEBUG_LOOP
            /* To debug temporarily */
            BYTE_SIZE = (int)floor(current_data->bit_size/8)+1;
            printf("Iter %d, bits %d data:",i, current_data->bit_size);
            for(j=0;j<BYTE_SIZE;j++)
            {
                printf(" %d",current_data->data[j]);
            }
            printf("\n");
#endif
            result = (*process)(bfs, current_data);
        }
    }else{
        /* Error bad formatted bit_field_data_array */
        result = ERROR;
    }
    return result;
}

RESULT write_bitfieldstream_data_array(
    struct bitfieldstream *const bfs,
    struct bit_field_data_array const * const bfda
    )
{
    RESULT result = ERROR;
    result = process_bitfieldstream_data_array(bfs,bfda,write_bitfieldstream_data);
    return result;
}

RESULT read_bitfieldstream_data_array(
    struct bitfieldstream *const bfs,
    struct bit_field_data_array * const bfda)
{
    RESULT result = ERROR;
    result = process_bitfieldstream_data_array(bfs,bfda,read_bitfieldstream_data);
    return result;
}

RESULT copy_bit_field_data(
    struct bit_field_data * const source,
    struct bit_field_data * const dest,
    unsigned int BIT_SIZE 
)
{
    int const BYTE_SIZE = (int)floor(BIT_SIZE/8)+1;
    RESULT result = OK;
    result = validate_bitfieldstream_data(source);
    result = validate_bitfieldstream_data(dest);
    if(result == OK)
    {
        if(source->bit_size==0 || dest->bit_size==0)
        {
            result = ERROR;
        }
    }
    if(result == OK)
    {
        memcpy(dest->data,source->data,BYTE_SIZE);
    }
    return result;
}


/* Clean the contents of the struct for reuse */
RESULT clean_bit_field_data(
    struct bit_field_data * const bfd, int const value)
{
    RESULT result = OK;
    int const BYTE_SIZE = (int)floor(bfd->bit_size/8)+1;
    result = validate_bitfieldstream_data(bfd);
    if(result == OK)
    {
        if(bfd->bit_size>0)
        {
            memset(bfd->data,value,BYTE_SIZE);
        }
    }
    return result;
}

/* Clean the contents of the array for reuse */
void clean_bit_field_data_array(struct bit_field_data_array * const bfda)
{
    unsigned int i = 0;
    struct bit_field_data * bfd_p = bfda->bitfields;
    for(
        i=0;
        i<bfda->size;
        i++,bfd_p++
    )
    {
        clean_bit_field_data(bfd_p,0);
    }
}

RESULT set_bit_field_data(struct bit_field_data * const bfd,
    unsigned int bit_size,
    WORD_TYPE * const data)
{
    RESULT result = ERROR;
    if(data != NULL)
    {
        result = OK;
    }
    if(result == OK)
    {
        if(bit_size == 0)
        {
            result = ERROR;
        }
    }
    if(result == OK)
    {
        bfd->bit_size = bit_size;
        bfd->data = data;
        result = OK;
    }
    return result;
}

RESULT init_bit_field_data_array(struct bit_field_data_array * const bfda,
    unsigned int AMOUNT,
    struct bit_field_data * const bfd_a)
{
    RESULT result = OK;
    if(AMOUNT == 0)
    {
        result = ERROR;
    }
    if(result==OK)
    {
        if(bfd_a==NULL)
        {
            result = ERROR;
        }
    }
    if(result == OK)
    {
        bfda->size = AMOUNT;
        bfda->bitfields = bfd_a;
    }
    return result;
}

/* Copy data to BIT_FIELD_DATA */
RESULT copy_to_bit_field_data(
    struct bit_field_data * const bfd,
    unsigned int BIT_SIZE,
    WORD_TYPE * const data)
{
    RESULT result = OK;
    struct bit_field_data other = {0};
    result = set_bit_field_data(&other,BIT_SIZE,data);
    if(result == OK)
    {
        result = copy_bit_field_data(&other,bfd,BIT_SIZE);
    }
    return result;
}

/* Copy data from BIT_FIELD_DATA */
RESULT copy_from_bit_field_data(
    struct bit_field_data * const bfd,
    unsigned int BIT_SIZE,
    WORD_TYPE * const data)
{
    RESULT result = OK;
    struct bit_field_data other = {0};
    result = set_bit_field_data(&other,BIT_SIZE,data);
    if(result == OK)
    {
        copy_bit_field_data(bfd,&other,BIT_SIZE);
    }
    return result;
}