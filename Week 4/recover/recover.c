#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

const int BLOCK = 512;

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: ./recover FILE\n");

        return 1;
    }

    FILE *card = fopen(argv[1], "r");
    if (card == NULL)
    {
        printf("Could not open file\n");
    }

    uint8_t buffer[BLOCK];

    int jpeg_count = 0;

    char filename[8];

    FILE *image = NULL;

    // While there's still data left to read from the memory card
    while (fread(buffer, 1, 512, card) == 512)
    {
        if ((buffer[0] == 0xff) && (buffer[1] == 0xd8) && (buffer[2] == 0xff) && ((buffer[3] & 0xf0) == 0xe0))
        {
            if (jpeg_count == 0)
            {
                sprintf(filename, "%03i.jpg", jpeg_count);

                image = fopen(filename, "w");

                fwrite(buffer, 1, 512, image);

                jpeg_count++;
            }
            else if (jpeg_count > 0)
            {
                fclose(image);

                sprintf(filename, "%03i.jpg", jpeg_count);

                image = fopen(filename, "w");

                fwrite(buffer, 1, 512, image);

                jpeg_count++;
            }
        }
        else
        {
            if (image != NULL)
            {
                fwrite(buffer, 1, 512, image);
            }
        }
        // Create JPEGs from the data
    }
    
    fclose(image);
}

