
 #include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "types.h"
#include "common.h"
#include "decode.h"

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    // Validate stego image file extension
    if (strstr(argv[2], ".bmp") && strcmp(strstr(argv[2], ".bmp"), ".bmp") == 0)
    {
        printf("BMP validated successfully\n");
        decInfo->stego_image_fname = argv[2];
    }
    else
    {
        printf("INFO : ERROR : Not a .bmp file\n");
        return e_failure;
    }

    // Set secret data output filename
    if (argv[3] != NULL)
    {
        // Check if argv[3] has an extension
        if (strrchr(argv[3], '.') == NULL)
        {
            // No extension — add ".txt"
           snprintf(decInfo->output_fname, sizeof(decInfo->output_fname), "%s.txt", argv[3]);
            printf("INFO : Output file extension not mentioned. Creating %s as default\n", decInfo->output_fname);
        }
        else
        {
            // Already has extension — use as-is
            sprintf(decInfo->output_fname, "%s", argv[3]);
            printf("INFO : Output file name with extension is %s\n", decInfo->output_fname);
        }
        // Point to the filename we stored
        decInfo->output_data_fname = decInfo->output_fname;
    }
    else
    {
        // No filename provided — use default
        sprintf(decInfo->output_fname, "output.txt");
        decInfo->output_data_fname = decInfo->output_fname;
        printf("INFO : Output file not mentioned. Creating output.txt as default\n");
    }
    return e_success;
}

Status files_open(DecodeInfo *decInfo)//open files
{
    if (decInfo->stego_image_fname == NULL || strlen(decInfo->stego_image_fname) == 0)
    {
        printf("Stego image file name is empty\n");
        return e_failure;
    }

    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");//open the stego in read mode
    if (decInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "Unable to open file %s\n", decInfo->stego_image_fname);
        return e_failure;
    }
    if (decInfo->output_data_fname == NULL || strlen(decInfo->output_data_fname) == 0)
    {
        fprintf(stderr, "Secret data file name is empty\n");
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }
     if (strlen(decInfo->file_extn) > 0)
    {
        strcat(decInfo->output_data_fname, ".txt");  // Add decoded extension
    }
    decInfo->fptr_output_data = fopen(decInfo->output_data_fname, "w");
    if (decInfo->fptr_output_data == NULL)
    {
        perror("fopen");
        printf( "Unable to open file \n");
        //fclose(decInfo->fptr_stego_image);
        return e_failure;
    }

    return e_success;
}
Status decode_image_to_data(DecodeInfo *decInfo)
{
    decInfo->decode_data[0] = 0; // Always reset before reuse
    for (int j = 0; j < 8; j++)//loop runs thriugh each byte 
    {
        decInfo->decode_data[0] |= (decInfo->str[j] & 1) << (7 - j);  // extract lsb bit and reconstruct as byte
    }
    return e_success;
}
Status decode_magic_string(DecodeInfo *decInfo)
{
    //input from the user 
    fseek(decInfo->fptr_stego_image, 54, SEEK_SET); // skip BMP header
    for (int i = 0; i < strlen(MAGIC_STRING); i++)//loop through each character
    {
        if (fread(decInfo->str, 8, 1, decInfo->fptr_stego_image) != 1)//read 8 bytes from stego image
            return e_failure;

       // decInfo->decode_data[0] = 0;
        decode_image_to_data(decInfo);//decode data from image
        decInfo->decode_data[0];
        if (decInfo->decode_data[0]!= MAGIC_STRING[i])//compare magic string
        {
            return e_failure;
        }
    }
    printf("decoded magic string successfully\n");
    return e_success;
}

Status decode_size_to_data(DecodeInfo *decInfo)//decode size from image
{
    if (fread(decInfo->output_file_size, 32, 1, decInfo->fptr_stego_image) != 1)//read 32 bytes from stego image
        return e_failure;

    decInfo->image_data_size = 0;
    for (int i = 0; i < 32; i++)
    {
        decInfo->image_data_size |= (decInfo->output_file_size[i] & 1) << (31-i);//extract the lsb bit and reconstruct as byte
    }
    return e_success;
}

Status decode_file_extn_size(DecodeInfo *decInfo)//decode file extension size
{
    if (decode_size_to_data(decInfo) != e_success)//decode data from image
    {
        return e_failure;
    }
    printf("INFO : File extension size %d\n", decInfo->image_data_size);
    printf("decoded secret file extension size\n");
    return e_success;
}

Status decode_file_extn(DecodeInfo *decInfo)//decode file extension
{

    for (int i = 0; i < decInfo->image_data_size; i++)//loop through each character
    {
        if (fread(decInfo->str, 8, 1, decInfo->fptr_stego_image) != 1)//read 8bytes from stego image
            return e_failure;

        decInfo->decode_data[0] = 0;
        decode_image_to_data(decInfo);//decode image data to character
         //printf("%c", decInfo->decode_data[0]);//print decoded character
        //decode_image_to_data(decInfo);
    }
   // printf("INFO : File pointer is %ld\n", ftell(decInfo->fptr_stego_image));
   printf("\ndecoded secret file extension successfully\n");
    return e_success;
}

Status decode_file_size(DecodeInfo *decInfo)//decode file size
{
    if (decode_size_to_data(decInfo) != e_success)//decode size from image data
        return e_failure;

    printf("INFO : File size %d\n", decInfo->image_data_size);
    //printf("INFO : File pointer is %ld\n", ftell(decInfo->fptr_stego_image));
    printf("decoded secret file size successfully\n");
    return e_success;
}
Status decode_file_data(DecodeInfo *decInfo)//decode file data
{
    for (int i = 0; i < decInfo->image_data_size; i++)//loop through each character
    {
        if (fread(decInfo->str, 8, 1, decInfo->fptr_stego_image) != 1)//read 8 bytes from stego image
            return e_failure;

        decInfo->decode_data[0] = 0;
        decode_image_to_data(decInfo);//decode image data to character
       //printf("%c", decInfo->decode_data[0]);
        fputc(decInfo->decode_data[0], decInfo->fptr_output_data);
    }
  //  printf("INFO : File pointer is %ld\n", ftell(decInfo->fptr_stego_image));
  printf("decoded file data successsfully\n");
    return e_success;
}

Status do_decoding(DecodeInfo *decInfo)
{
    if (files_open(decInfo) != e_success)//open files for decoding
    {
        printf("Unable to open files\n");
        return e_failure;
    }
    //  printf("files open successfully\n");
     
    if (decode_magic_string(decInfo) != e_success)//decode magic string
    {
        printf("Unable to decode magic string\n");
        return e_failure;
    }
    if (decode_file_extn_size(decInfo) != e_success)//decode file extension size
    {
        printf("Unable to decode file extension size\n");
        return e_failure;
    }
    // printf("decoded decret file extension size\n");
    if (decode_file_extn(decInfo) != e_success)//decode extension
    {
        printf("Unable to decode secret file extension\n");
        return e_failure;
    }
    // printf("decoded secret file extension successfully\n");
    if (decode_file_size(decInfo) != e_success)//decode file size
    {
        printf("Unable to decode secret file size\n");
        return e_failure;
    }
    if (decode_file_data(decInfo) != e_success)//decode data0
    {
        printf("Unable to decode secret file data\n");
        return e_failure;
    }
    fclose(decInfo->fptr_stego_image);
    fclose(decInfo->fptr_output_data);

    return e_success;
} 
//     // return e_success;
//     fclose(decInfo->fptr_stego_image);
//     fclose(decInfo->fptr_secret_data);

//     