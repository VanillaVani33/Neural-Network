

READ ME ---------------------------------------------------------------------------

When opening this project, 
you HAVE to create a new file containing main with the cpp extension.
then you can copy the contents of "Main.cu" onto your new main file 
with ".cpp" file extension.

the program will not work if you dont do this, the compiler is very picky 
with file extensions like that.

CHANGE FILE DIRECTORIES IN MAIN -----------------------------------------------------

When you bring up the program, make sure to change the macros to the path to 
the corresponding folder folder.

For example: 
MNIST_digits has my directory
just change it to your directory (wherever you stored the MNIST digit data)

CHANGE CPU/GPU SETTINGS -------------------------------------------------------------

To change whether the program runs on the GPU or the CPU, goto the file in
"Neural Network\CuvaWorks\cuvaworks_cuda_include.h"
And follow the instructions there.