#include <iostream>
#include <fstream>
#include <string>

// Import mma_debug from MmaIO (replicated here)
#define MMA_DEBUG 1
#if MMA_DEBUG
    #define mma_debug std::cout
#else
    #define mma_debug if (false) std::cout
#endif

// Import mma_err from MmaIO
void mma_err(int err_code, std::string errdesc);

// Import tokenizer functions from Tokenizer
void tokenize(std::istream& program_file);
void dump();   // write tokens to tokens.txt

int main(int argc, char* argv[])
{
    if (argc < 3)
    {
        mma_err(0, "No arguments to parse.");
        return 1;
    }

    if (std::string(argv[2]) == "--readfile")
    {
        std::fstream program_file(argv[1]);

        if (!program_file.is_open())
        {
            mma_err(1, "File cannot be opened.");
            return 1;
        }

        // Tokenize the whole file
        tokenize(program_file);

        program_file.close();

        // Dump tokens to tokens.txt
        dump();
    }

    return 0;
}