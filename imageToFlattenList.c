#include <stdio.h> // for printf() and intput and output functions
#include <stdlib.h> // for malloc() and free() 
#include <string.h> // for string functions
#include <math.h> // for round() func to get the int val out of float val (1.2) ==> (1) and (1.9) ==> (2)
#include <unistd.h> // for checking if a file exist access("file.txt", F_OK)
#include <dirent.h> // for opendir() and readdir() and closedir() 
#include <sys/stat.h> // for stat() and  mkdir() , to check file types and creating folders
#include <time.h> // time library to calculate 'Execution Time'


const char * GetLastPart(const char * Path){
    const char* f = strrchr(Path, '\\');
    if (!f) f = strrchr(Path, '/');
    return f ? f + 1 : Path;
}


int PathExists(const char * PathName){  
    return access(PathName, F_OK) == 0;
}

void CreateDir(const char * Path){
    if (!PathExists(Path)) {mkdir(Path);}
}

// this following function is made by ai , and it is the only thing that was made by ai , cuz it was just a pain to remember all those string library functions.
char* replace_extension(const char* old_ext, const char* filename, const char* new_ext) {
    char* result= (char*)malloc(strlen(filename) + strlen(new_ext) - strlen(old_ext) + 1);
    if (!result) return NULL;
    strcpy(result, filename);
    char* pos = strstr(result, old_ext);
    if (pos != NULL) {strcpy(pos, new_ext);}
    return result;
}

// From jpg to ppm
void ProcessImage(const char * ImagePath, const char * BinPath){
    char * ppmName = replace_extension(".jpg", ImagePath , ".ppm"); // getting the new name of the image (jpg to ppm)
    char command_ffmpeg[600];

    // with this command we are gonna create a ppm file out of the jpg image file
    // the -loglevel quiet flag is to not let ffmpeg output the convert detail 
    // the -y flag tells ffmpeg to overwrite the ppm file if it already existed
    sprintf(command_ffmpeg , "ffmpeg -i \"%s\"  \"%s\" -loglevel quiet -y", ImagePath, ppmName);
    system(command_ffmpeg);

    if (PathExists(ppmName)) {printf("\nSUCCEEDED : ffmpeg -i \"%s\"  \"%s\" -loglevel quiet -y\n", ImagePath, ppmName);}
    else {free(ppmName); printf("\nFAILED : ffmpeg -i \"%s\"  \"%s\" -loglevel quiet -y\n", ImagePath, ppmName); return;}


    // Read the image as whole
    FILE * image = fopen(ppmName, "rb");
    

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
    
    unsigned char rgb[3];

    // Read the body 
    // reading 3 bits at the time to saparate the rgb values 
    for (int i = 0; i < total_pixels; i++){
        fread(rgb, 1, 3, image);
        PixelList[i] = (round((0.299 * rgb[0]) + (0.587 * rgb[1]) + (0.114 * rgb[2]))) / 255 ; 
        // to get the grayscale value and make it a float ranged from 0.0 to 1.0 
        // to tain our ai model we do not need the colors , we only need the BlackAndWhite values
    }

    fclose(image);

    // for (int i = 0; i < total_pixels; i = i + ((total_pixels / 4)-1)){
    //     printf("\n    PixelList[%d] = %f", i , PixelList[i]);
    // }
    // printf("\n");

    printf("\n\nPIXEL NUMBER : %d\n\n" , total_pixels);


    // append to the .bin file of this folder
    FILE *BinFile = fopen(BinPath, "ab");
    if (BinFile) {
        fwrite(PixelList, sizeof(float), total_pixels, BinFile);
        fclose(BinFile);
    }

    printf("\n'%s' file was created successfully \n" , BinPath);


    free(PixelList);
    remove(ppmName);// this delete the ppm files , so this code do not fill my directory with not_anumore_wanted files  
    free(ppmName);
}

// func recurcive to walk throuh the folder tree structure
void Traverse(const char * InputPath, const char * outputPath){
    DIR *dir = opendir(InputPath);
    if (!dir) return;

    // create a mmirror folder in 'out' 
    CreateDir(outputPath);

    char binFilePath[512];
    sprintf(binFilePath, "%s\\%s.bin", outputPath, GetLastPart(InputPath));

    // from here to the end of this function is ai , i am sorry , it can't help it , i hate struct stuff , and recursive too.
    // not that i hate them but the fact that i need to learn them again bring bad memory from my exam period university time haha.
    struct dirent *entry;
    struct stat st;

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) continue;

        char fullInPath[512];
        char fullOutPath[512];
        sprintf(fullInPath, "%s\\%s", InputPath, entry->d_name);
        sprintf(fullOutPath, "%s\\%s", outputPath, entry->d_name);

        stat(fullInPath, &st);

        if (S_ISDIR(st.st_mode)) {
            // It's a folder: Recurse into it
            Traverse(fullInPath, fullOutPath);
        } else if (strstr(entry->d_name, ".jpg")) {
            // It's an image: Process into this folder's .bin
            ProcessImage(fullInPath, binFilePath);
        }
    }
    closedir(dir);

}



int main(int argc, char *argv[]) {
    // Execution Time
    clock_t start = clock();

    if(argc > 1){
        // the argv[0] is by default the path of the running exe file like (C:\Users\UserName\Desktop\Projects\run.exe)
        // thus the first arguments is what come after the default , argv[1] , and the second arguments if exist is argv[2] , and so on .

        const char *outBase = "out";
        CreateDir(outBase);


        for (int i = 1; i < argc; i++){
            struct stat st;
            // the 'stat' is a func that tell us the state of a file or a folder
            // and if it return a value that is not 0 , that mean the file or the folder sis not exist 
            // if there is no such thing exist , then we continiue to the next argument , cuz we have nothing to do something that did not exist 
            if (stat(argv[i], &st) != 0){ printf("\nThere is no such File/Folder\n"); continue;}
            // but why not use 'access' like (access(argv[i], F_OK)) ?? cuz 'access' tell you if it exist or not but not its statu (folder or file)

            if (S_ISDIR(st.st_mode)){// check if it is a directory to use the recursive Traverse func
                printf("\nProceed with Folder : %s\n" , argv[i]);
                char outPath[600];
                sprintf(outPath, "%s\\%s", outBase, argv[i]);
                Traverse(argv[i], outPath);
            }// the real condition is not (is it a file or a dir )
            // it is also (what type is this file ?)
            else if (strstr(argv[i], ".jpg")){// that is why we are chicking if it exactly an image file with jpg format
                // and strstr() fuct see if the string2(".jpg") occure in string1(argv[i])
                printf("\nProceed with File : %s\n" , argv[i]);
                char rootBin[512];
                char cwd[256]; // 'cwd' is short for "Current Working Directory" , meaning where is the directory that we are working currently on (like 'pwd' command in linux)
                getcwd(cwd, sizeof(cwd));// getcwd() return the Current Working Directory
                sprintf(rootBin, "%s\\%s.bin", outBase, GetLastPart(cwd));
                ProcessImage(argv[i], rootBin);
            }
        }

    }
    else{
        printf("you should give the Folder name or image name or both as many as you want after the .ext like (hello.exe --FolderName)");
    }

    //Execution Time
    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Execution time: %f seconds\n", time_spent);
    return 0;
}
