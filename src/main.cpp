#include "core/Plazza.hpp"

int main(int argc, const char **argv)
{
    plazza::Plazza plazza(argc, argv);
    plazza.run();

    return plazza.getExitCode();
}
