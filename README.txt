**************FOR FUTURE OPENGL SETUP HASSLE MITIGATION**************

get glfw with .h,.cpp ,.a and ,.dll file -> put all these things in the codeblocks mingw global folder
get glad with .c and .h -> put .c in the mingw folder for global include and keep the .c file in the project
get stb_image.h and put it in mingw global header folder
	to use stb make a .c file and in that write #define STB_IMAGE_IMPLEMENTATION and #include<stb_image.h> and then continue to use stb_image.h wherever you want
get ImGui and follow the Victor Gordon tutorial -> its straightforward 
all of thewse could be found in the libraries and includes for opengl in the C++ projects folder


*****************Linker Flags***********************
glfw3
gdi32
opengl32



BYE


