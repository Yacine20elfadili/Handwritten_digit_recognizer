# Handwritten_digit_recognizer

## Word
hello everyone , i hope that you are doing well .

i am very exited not just about this project but about the fact that i will not be using ai to generatemy code .
lately  ,i have been watching a guy on YouTube that do just coding  , @HirschDaniel , and he was just coding in pure C .
The fact that amazes me , from the perspecive of someone (me) that have been using ai more times than a day  , is that he does not use AI at all .
That made me realize how much fun coding is !! made me also realize how much fun AI stole for me .

So , i decided to do , after a very long time , my first project hand coded with no ai (not 100% but 90% hahah)

so what is the project about ? well , it is about ai , funny , but i am going to build a model or neural network , or whatever the name is , that take image as input and tell me what digit is this image represent , from 0 to 9 .

this is acually have been done looooong ago , but it does not matter n most of them uses python , and for me python is like a cheat code for C .
i did not say python is a bad language , it is a very great programming language .

the problem with python is that if i use it i am not gonna learn anything , it makes coding easy and that is not what i want now!!!

i never heard of anyone did this in C , but i did not hear it was unpossible .
I do not care if I fail or succeed , cuz at least i tried .

and i think i am doing a progress !!

## How to use 

well , i am just starting so there is no actual modell here , but the first step i have to do is to make training data for the ai i am gonna train , cuz for training you need to give numbers not images or whatever .

this MVP C code (imageToFlattenList.c) , it just when you have it a jpg image  , it will give in return a .bin file that have all the image pixels data the ai needs .

so to run , you have to install a C compiler , gcc

go to https://www.msys2.org/ and download "msys2-x86_64-20251213.exe" that is for windows and double click it for the installation.

then open the windows start menu and open MSYS2 UCRT64 terminal

then run this 
```bash 
pacman -Syu
```
and wait for the installation then run this after 
```bash 
pacman -S mingw-w64-ucrt-x86_64-gcc
```
and wait for the installation 
(and if the terminal windows closed ant any part of the instalation , just reopen it and redo the command)

after that 
Open Windows Settings → Search "Environment Variables" → click "Edit the system environment variables"
Click "Environment Variables" → under "System variables", find Path → click "Edit"
Click "New" and add: C:\msys64\ucrt64\bin
Click OK on all dialogs

now you should close all the terminal windows you have + all the opened code editors 

after reopenning a terminal check 
```bash 
gcc --version
```
and the output shall be like
(
gcc (Rev11, Built by MSYS2 project) 15.2.0
Copyright (C) 2025 Free Software Foundation, Inc.
This is free software; see the source for copying conditions.  There is NO
warranty; not even for MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
)

then you can navigate to the .c file path and run 
```bash 
gcc imageToFlattenList.c -o imageToFlattenList.exe
```
and 
after preparing a jpg image beforhand 
run
```bash 
./imageToFlattenList.exe test.jpg
```

 - the initial commit is a code that can only work with one image as an argument
 - the sec commit work with only folder that have direct images in them with no folder between them , it can have multiple folder as agruments
 - the thirst commit (comming soon)