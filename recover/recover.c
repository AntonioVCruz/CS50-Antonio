#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    // Check command-line arguments
    if (argc != 2)
    {
        printf("Usage: ./recover card.raw\n");
        return 1;
    }

    // Open files and determine scaling factor
    FILE *input = fopen(argv[1], "r");
    if (input == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    char *filename = "###.jpeg";

    // Read chuncks of 512 bytes of memory in search of a JPEG
    uint8_t buffer[512];
    int i = 0;
    while (fread(&buffer, sizeof(buffer), 1, input) != 512)
    {
        if (i == 0)
        {
            if ((buffer[0] == 0xff || buffer[1] == 0xd8 || buffer[2] == 0xff || (buffer[3] & 0xf0) == 0xe0))
            {
                i++;
                sprintf(filename, "%03i.jpg", i);
                FILE *img = fopen(filename, "w");
                fwrite(&buffer, sizeof(buffer), 1, img);
            }
            else
            {
                continue;
            }
        }
        else
        {
            if ((buffer[0] == 0xff || buffer[1] == 0xd8 || buffer[2] == 0xff || (buffer[3] & 0xf0) == 0xe0))
            {
                fclose(filename);
                i++;
                sprintf(filename, "%03i.jpg", i);
                FILE *img = fopen(filename, "w");
                fwrite(&buffer, sizeof(buffer), 1, img);
            }
            else
            {
                fwrite(&buffer, sizeof(buffer), 1, img);
            }
        }
    }
}
