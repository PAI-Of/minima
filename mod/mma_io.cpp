#include <iostream>
#include <string>

// Provide the mma_debug macro definition
#define MMA_DEBUG 1
#if MMA_DEBUG
    #define mma_debug std::cout
#else
    #define mma_debug if (false) std::cout
#endif

/**
 * @brief MinimaError handling function.
 * @param err_code Error Number
 * @param errdesc Error Description
 */
void mma_err(int err_code, std::string errdesc)
{
    std::cout << "MinimaError: " << err_code << " - " << errdesc << '\n';
}