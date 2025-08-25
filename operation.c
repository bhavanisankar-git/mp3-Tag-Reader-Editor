    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include "mp3tagreader.h"
    void convertToLittleEndian(void *a, int size)
    {
        char *left = (char *)a;             //base address
        char *right = left + size - 1;      //last byte address

        // left < right compares pointer values, i.e., addresses, not the contents at those addresses.
        while (left < right)             
        {
            char temp = *left;
            *left = *right;
            *right = temp;

            left++;
            right--;
        }
    }

    // main
    void viewpart(char filename[])
    {
        FILE *fp;
        char tag[5];
        int sizeofcontent;
        char *content;
        fp = fopen(filename, "rb");
        if (fp == NULL)
        {
            printf("Error while opening file\n");
            return;
        }
        fseek(fp, 10, SEEK_SET);
        printf("---------------------------------------\n");
        printf("MP3 Tag Reader & Editor for ID3v2 :\n");
        printf("---------------------------------------\n");
        for (int i = 0; i < 6; i++)
        {
            fread(tag, 1, 4, fp);
            tag[4] = '\0'; // terminating with null because its stored in raw bytes format

            fread(&sizeofcontent, sizeof(int), 1, fp); // reading content size
            convertToLittleEndian(&sizeofcontent, sizeof(int));
            content = malloc(sizeofcontent + 1); // allocating memory dynamically for content + 1 null byte
            fseek(fp, 2, SEEK_CUR);              // skip 2 bytes

            fread(content, 1, sizeofcontent, fp); // reading content
            content[sizeofcontent] = '\0';

            char *printcontent = content;
            // if (sizeofcontent > 1 && (content[0] == '\0' || content[0] == '\0'))
            printcontent = content + 1; // skipping encoding byte

            if (strcmp(tag, "TIT2") == 0)
                printf("Title : %s\n", printcontent);
            else if (strcmp(tag, "TPE1") == 0)
                printf("Artist : %s\n", printcontent);
            else if (strcmp(tag, "TALB") == 0)
                printf("Album : %s\n", printcontent);
            else if (strcmp(tag, "TYER") == 0)
                printf("Year : %s\n", printcontent);
            else if (strcmp(tag, "TCON") == 0)
                printf("Genre : %s\n", printcontent);
            else if (strcmp(tag, "COMM") == 0)
                printf("Comment : %s\n", printcontent);

            free(content);
        }
        printf("---------------------------------------\n");
    }

    void edit(char filename[], char modifier[], char newcontent[])
    {
        FILE *samfp, *tempfp;

        samfp = fopen(filename, "rb");
        tempfp = fopen("tempFile.mp3", "wb");
        if (!samfp || !tempfp)
        {
            printf("Error opening file.\n");
            return;
        }

        char header[10];
        fread(header, 1, 10, samfp);
        fwrite(header, 1, 10, tempfp); // copy header

        char tag[5], flags[2];

        int oldsize, newsize;
        char *oldcontent;
        char encoding = 0x00;

        for (int i = 0; i < 6; i++)
        {
            fread(tag, 1, 4, samfp);
            tag[4] = '\0';

            char sizeBytes[4];        
            fread(sizeBytes, 1, 4, samfp);   
            oldsize = (sizeBytes[0] << 21) | (sizeBytes[1] << 14) | (sizeBytes[2] << 7) | sizeBytes[3]; // converting big endian into little endian

            // convertToLittleEndian(&oldsize,sizeof(int));

            fread(flags, 1, 2, samfp);

            oldcontent = malloc(oldsize);
            fread(oldcontent, 1, oldsize, samfp); // includes encoding byte + content

            int flag = 0;
            if ((strcmp(tag, "TIT2") == 0 && strcmp(modifier, "-t") == 0) ||
                (strcmp(tag, "TPE1") == 0 && strcmp(modifier, "-a") == 0) ||
                (strcmp(tag, "TALB") == 0 && strcmp(modifier, "-A") == 0) ||
                (strcmp(tag, "TYER") == 0 && strcmp(modifier, "-y") == 0) ||
                (strcmp(tag, "TCON") == 0 && strcmp(modifier, "-C") == 0) ||
                (strcmp(tag, "COMM") == 0 && strcmp(modifier, "-c") == 0))
            {
                flag = 1;
            }

            // Write to new file
            fwrite(tag, 1, 4, tempfp);

            // printf("%s",modifier);

            if (flag)
            {
                newsize = strlen(newcontent) + 1; // +1 for encoding byte

    

                convertToLittleEndian(&newsize, sizeof(int));
                fwrite(&newsize, sizeof(int), 1, tempfp);

                fwrite(flags, 1, 2, tempfp);
                fwrite(&encoding, 1, 1, tempfp); // write encoding
                fwrite(newcontent, 1, strlen(newcontent), tempfp);
            }
            else
            {
                fwrite(sizeBytes, 1, 4, tempfp);
                fwrite(flags, 1, 2, tempfp);
                fwrite(oldcontent, 1, oldsize, tempfp);
            }

            free(oldcontent);
        }
        char ch;
        while (fread(&ch, 1, 1, samfp) > 0)
        {
            fwrite(&ch, 1, 1, tempfp);
        }

        fclose(samfp);
        fclose(tempfp);
        remove(filename);
        rename("tempFile.mp3", filename);
        printf("Tag successfully edited and saved\n");
    }

