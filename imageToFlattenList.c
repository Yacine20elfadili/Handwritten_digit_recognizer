#include <stdio.h> // for printf() and intput and output functions
#include <stdlib.h>// for malloc() and free() 
#include <string.h> // for string functions
#include <math.h> // for round() func to get the int val out of float val (1.2) ==> (1) and (1.9) ==> (2)
#include <unistd.h> // for checking if a file exist access("file.txt", F_OK)
#include <time.h> // time library to calculate 'Execution Time'

int FolderFileExists(const char *folderfilename) {
    if (access(folderfilename, F_OK) == 0) {
        return 1; // 1 for 'DoExist'
    }
    return 0; // 0 for 'NotExist'
}

// this following function is made by ai , and it is the only thing that was made by ai , cuz it was just a pain to remember all those string library functions.
char* replace_extension(const char* old_ext, const char* filename, const char* new_ext) {
    char* result;
    char* pos;

    // Allocate memory for the result
    result = (char*)malloc(strlen(filename) + strlen(new_ext) - strlen(old_ext) + 1);
    if (!result) return NULL;

    // Copy the filename
    strcpy(result, filename);

    // Find the old extension
    pos = strstr(result, old_ext);
    if (pos != NULL) {
        // Shift or truncate the string based on new extension length
        memmove(pos + strlen(new_ext), pos + strlen(old_ext), strlen(pos + strlen(old_ext)) + 1);
        // Insert the new extension
        memcpy(pos, new_ext, strlen(new_ext));
    }

    return result;
}

int main(int argc, char *argv[]) {
    // // Execution Time
    // clock_t start = clock();

    if(argc > 1){
        // the argv[0] is by default the path of the running exe file like (C:\Users\UserName\Desktop\Projects\run.exe)
        // thus the first arguments is what come after the default , argv[1] , and the second arguments if exist is argv[2] , and so on .
        for(int x = 1 ; x < argc ; x++){
            printf("\n\ndoing the folder %s\n\n" , argv[x]);

            if (FolderFileExists(argv[x])) {printf("%s Folder path exists!\n" , argv[x] );} else {printf("%s folder does not exist!\n\nSKIIIP\n\n" , argv[x]); continue;}
            // there is no point in working on something that did not even exist .

            // Getting all the images names in a giving folder name by the argv 

            char ImageNames[200][50]; // 200 names max, 50 chars each
            int ImagesCount = 0;


            char command_ls[200];
            sprintf(command_ls, "dir %s\\*.jpg /b" , argv[x]);

            FILE * cmd = popen(command_ls , "r");
            char hold[50];
            while(fgets(hold, sizeof(hold), cmd)){
                // remove the \n at the end of each line
                hold[strcspn(hold, "\n")] = 0;
                // make it Full path
                sprintf(ImageNames[ImagesCount] ,  "%s\\%s", argv[x], hold);
                ImagesCount++;
            }
            pclose(cmd);

            // Create out folder where .bin file should be
            char * output = "out";
            char command_mkdir[100]; // preparing a space for the whole following command that is gonna be executed
            sprintf(command_mkdir, "mkdir %s "  , output);
            if(FolderFileExists(output)) {printf("\noutput folder was created \n"); }
            else{
                system(command_mkdir) ;
                printf("\noutput folder IS created \n");   
            }

            // make the bin file name for all not for each
            char *BinFile = malloc(50 * sizeof(char));
            sprintf(BinFile, "%s\\%s.bin", output , argv[x]);
            

            for(int i = 0 ; i < ImagesCount ; i++){
                printf("\n ImageNames[%d] = %s\n" , i , ImageNames[i]);
            }


            printf("Creating the Bin file %s \n" , BinFile);
            for(int j = 0 ; j < ImagesCount ; j++ ){
                printf("Doing ImageNames[%d] =  %s \n" , j , ImageNames[j]);
                char * ppmName = replace_extension(".jpg", ImageNames[j], ".ppm"); // getting the new name of the image (jpg to ppm)

                printf("ffmpeg -i %s  %s -loglevel quiet\n"  , ImageNames[j]  , ppmName);

                char command_ffmpeg[200]; // preparing a space for the whole following command that is gonna be executed
                sprintf(command_ffmpeg, "ffmpeg -i %s  %s -loglevel quiet"  , ImageNames[j]  , ppmName); 
                system(command_ffmpeg); // like rinning "ffmpeg -i image.jpg image.ppm -loglevel quiet" , and (-loglevel quiet) so the ffmpeg do not show its long output , useless for me.

                if (FolderFileExists(ppmName)) {printf("%s image file was created!!!\n" , ppmName );} 
                else {printf("ffmpeg did not work!!\nEXTE\n") ;return -1;}
                // if the image with ppm format did not exist >> ffmpeg failed >> exit programm.

                // Read the image as whole
                FILE * image;
                image = fopen(ppmName, "rb");
                if (!image) {fprintf(stderr, "PPM file do not exist , what the Hell man \n"); return -1;} // i do not think that this line will ever be executed  , but i will leave it there.
                free(ppmName);

                // the ppm image formate is a binary file that C language can access easily  , and it conatin two parts , the header and the body .
                // the header have all the metadata of the image ;
                //      format  , it can be either 'P6'(indicate that the file is Binary format) or 'P3'(indicate that the file is ASCII {text} format)
                //      width   , do you really need explanation to that ?? 
                //      height  , really ????
                //      max_val , this indicate that max value that R and G and B can use in a pixel , like if max_val == 32 , then the max value a pixel can have is RGB(32,32,32)
                // the body have the rgb values of each pixel one by one , 
                // like this 4 over 2 pixel image , the W is 4 and the H is 2 the maxval is 9 , format P6 , (123123123000000215215554)
                // so how many numbers ae there ? W * H * 3 = 4 * 2 * 3 = 24 number 
                // even though this (123123123000000215215554) is not actually how it looks 
                // this is how it looks :

                // // P6
                // // 4 2
                // // 255
                // // ff 00 00   00 ff 00   00 00 ff   ff ff ff
                // // ff ff ff   00 00 00   ff 00 ff   00 00 00    

            


                // Read the header
                char format[3];
                int width , height , max_val;
                fscanf(image, "%2s %d %d %d ", format, &width, &height, &max_val);

                int total_pixels = width * height;

                float * PixelList = malloc(total_pixels * sizeof(float));
                
                // Read the body 
                // reading 3 bits at the time to saparate the rgb values 
                for (int i = 0; i < total_pixels; i++) {
                    unsigned char rgb[3];
                    fread(rgb, 1, 3, image);
                    PixelList[i] = (round((0.299 * rgb[0]) + (0.587 * rgb[1]) + (0.114 * rgb[2]))); 
                    // to get the grayscale value and make it a float ranged from 0.0 to 1.0 
                }



                for (int i = 0; i < 4; i++) {
                    printf("PixelList[%d] = %f", i , PixelList[i]);
                }
                printf("\n");

                // Saving that image as flatten array data as .bin file for easier access for C
                // char * saveingName = replace_extension(".ppm" , ppmName , ".bin");
                const char *mode = FolderFileExists(BinFile) ? "ab" : "wb";
                FILE *saveFile = fopen(BinFile, mode);
                if (!saveFile) { fprintf(stderr, "Could not create or write on %s\n", BinFile); return -1; }
                fwrite(PixelList, sizeof(float), total_pixels, saveFile);
                fclose(saveFile);
                // free(mode);

                
                // // Reading the data that we written in the .bin file , just like a last check that it is readable
                // // not just checing if the bin file exist , but also checking if it readable 
                // FILE * readFile = fopen(BinFile, "rb");
                // float * buffer = malloc(total_pixels * sizeof(float));

                // if(fread(buffer, sizeof(float), total_pixels, readFile)){printf("saved!!\n");}else{printf("not saved\n");}
                
                // fclose(readFile);
                // free(buffer); 
                

                
                free(PixelList);    
                fclose(image);
            }
            free(BinFile);
        }
    }
    else{
        printf("you should give the Folder name after the .ext like (hello.exe --FolderName)");
    }

    // //Execution Time
    // clock_t end = clock();
    // double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    // printf("Execution time: %f seconds\n", time_spent);
    return 0;
}
