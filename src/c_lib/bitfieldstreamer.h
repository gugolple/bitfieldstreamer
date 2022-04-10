#ifndef BITFIELDSTREAMER_H
#define BITFIELDSTREAMER_H

/*
This library will only write char by char, may be considered other formats.
If WORD_SIZE is modified IS REQUIRED TO CHANGE THE begin TYPE to mirror the
change.
*/
/* Control of WORD_SIZE */
#define WORD_TYPE unsigned char
#define WORD_SIZE 8

/* UNDEFINE or COMMENT to disable ASSERT at init of struct */
#define INIT_ASSERT 1

/* POSSIBLE RETURNS */
/* #define RESULT_ERROR    0
 * #define RESULT_OK       1
 */
enum BITFIELDSTREAM_RESULT
{
    ERROR = 0,
    OK = 1
};

/* DATATYPE to handle the buffers */
struct bitfieldstream
{
    WORD_TYPE *begin;
    unsigned int bit_size;
    unsigned int current_word;
    unsigned int current_bit;
};

unsigned int calculateBytes(unsigned int const bitCount);

/* buffer_size is exptected to be an amount of WORD_SIZE */
/* and the handling of the buffer to be completily done with this H file */
/* This init will ASSESERT that the BITFIELDSTREAM is initialized to 0 */
enum BITFIELDSTREAM_RESULT init_bitfieldstream(
    struct bitfieldstream *const bfs,
    int const buffer_size,
    WORD_TYPE *buffer);

/* This one does not check the previous state of the BITFIELDSTREAM
 * it is only meant to use when you are very sure that you will never
 * leak memory.
 */
enum BITFIELDSTREAM_RESULT init_bitfieldstream_notclean(
    struct bitfieldstream *const bfs,
    int const buffer_size,
    WORD_TYPE *buffer);

/* buffer_size is exptected to be an amount of WORD_SIZE */
/* and the handling of the buffer to be completily done with this H file */
/* This WILL set the struct to all 0 */
enum BITFIELDSTREAM_RESULT init_bitfieldstream_clean(
    struct bitfieldstream *const bfs,
    int const buffer_size,
    WORD_TYPE *buffer);

enum BITFIELDSTREAM_RESULT memory_copy_bitfieldstream(
    struct bitfieldstream *const source,
    struct bitfieldstream *const dest,
    int const bit_count);

/* Move to begining to loop again */
enum BITFIELDSTREAM_RESULT reset_bitfieldstream(
    struct bitfieldstream *const bfs);

/* Write operations do not modify buffer */
enum BITFIELDSTREAM_RESULT write_bitfieldstream(
    struct bitfieldstream *const bfs,
    int const bit_count,
    WORD_TYPE *buffer);

/* Write operations do not modify buffer */
enum BITFIELDSTREAM_RESULT write_word_bitfieldstream(
    struct bitfieldstream *const bfs,
    int const bit_count,
    WORD_TYPE value);

/* Read operations modify buffer */
enum BITFIELDSTREAM_RESULT read_bitfieldstream(
    struct bitfieldstream *const bfs,
    int const bit_count,
    WORD_TYPE *buffer);
#endif