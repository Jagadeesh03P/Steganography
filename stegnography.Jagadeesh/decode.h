
#ifndef DECODE_H
#define DECODE_H

#include "types.h" // Contains user defined types

/* 
 * Structure to store information required for
 * encoding secret file to source Image
 * Info about output and intermediate data is
 * also stored
 */

#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 4//

typedef struct _DecodeInfo
{
   
    /* Stego Image Info */
    char *stego_image_fname;
    FILE *fptr_stego_image;
    char str[MAX_IMAGE_BUF_SIZE];//to hold 8 bytes read from the image at a time
    char output_file_size[4 * MAX_IMAGE_BUF_SIZE];//hole 32 bytes read from the image at a time
    uint image_data_size;//store the decoded size of some data
    char file_extn[MAX_FILE_SUFFIX];//stores the file extension(.txt)
    char output_fname[100]; //name of the output file where decoded data written
    char magic_string;
    //char secret_data_fname[MAX_IMAGE_BUF_SIZE];
    
    char *output_data_fname;
    FILE *fptr_output_data;
    char decode_data[MAX_IMAGE_BUF_SIZE];//temporarly hold decoded data

} DecodeInfo;

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform the encoding */
Status do_decoding(DecodeInfo *decInfo);

//Open Decode files/
Status files_open(DecodeInfo *decInfo);

//Decode Magic String/
Status decode_magic_string(DecodeInfo *decInfo);

//Image to data/
Status decode_image_to_data(DecodeInfo *decInfo);

//Size to data/
Status decode_size_to_data(DecodeInfo *decInfo);

//Decode secret file extn size/
Status decode_file_extn_size(DecodeInfo *decInfo);

//Decode secret file extn/
Status decode_file_extn(DecodeInfo *decInfo);

//Decode secret file size/
Status decode_file_size(DecodeInfo *decInfo);

//Decode secret file data/
Status decode_file_data(DecodeInfo *decInfo);

#endif

