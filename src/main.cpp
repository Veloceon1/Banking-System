#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>
#include "clsLoginScreen.h"


int main()
{

    while (true)
    {
        if (!clsLoginScreen::ShowLoginScreen())
        {
            break;
        }

    }

    return 0;
}
