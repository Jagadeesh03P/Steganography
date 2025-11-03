//DESCRIPTION
//NAME: Jagadeesh P     
//PROJECT NAME:LSB STEGNOGRAPHY
//DATE:13/09/2025
#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"
#include "common.h"
int main(int argc, char *argv[])
{
    EncodeInfo encInfo;
    DecodeInfo decInfo;
    OperationType operation;

    if (argc < 2)
    {
        printf("Usage:\n");
        printf("  Decoding: %s -d <stego.bmp> <output.txt>\n", argv[0]);
        printf("  Encoding: %s -e <source.bmp> <secret.txt> <output.bmp>\n", argv[0]);
        return 1;
    }

    operation = check_operation_type(argv);

if (operation == e_encode)
{
        if (argc<4)
        {
            printf("ERROR: Invalid number of arguments for encoding\n");
            printf("Usage: %s -e <source.bmp> <secret.txt> <output.bmp>\n", argv[0]);
            return 1;
        }
        if (read_and_validate_encode_args(argv, &encInfo) == e_failure)
        {
            printf("ERROR: Invalid encode arguments\n");
            return 1;
        }

        if (open_files(&encInfo) == e_failure)
        {
            printf("ERROR: Failed to open required files for encoding\n");
            return 1;
        }

        if (do_encoding(&encInfo) == e_failure)
        {
            printf("ERROR: Encoding failed\n");
            return 1;
        }

    printf("SUCCESS: Encoding completed successfully\n");
}
else if (operation == e_decode)
{
    if (argc<3)
    {
        printf("ERROR: Invalid number of arguments for decoding\n");
        printf("Usage: %s -d <stego_img.bmp> <output.txt>\n", argv[0]);
        return 1;
    }
    if (argc==5)
    {
        if(strcmp(MAGIC_STRING,argv[4])==0)
        {
            printf("matched\n");
        }
        else
        {
            printf(" magicstring not matched\n");
            return e_failure;
        }
    }
    if (read_and_validate_decode_args(argv, &decInfo) == e_failure)
    {
        printf("ERROR: Invalid decode arguments\n");
        return 1;
    }

    if (do_decoding(&decInfo) == e_failure)
    {
        printf("ERROR: Decoding failed\n");
        return 1;
    }
    printf("SUCCESS: Decoding completed successfully\n");
}
else
{
    printf("Invalide arguments\n");
}
return  0;
}