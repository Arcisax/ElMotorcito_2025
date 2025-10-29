#include "Motorcito.h"

using namespace ElMotorcito;

int main(int, char**)
{
    Motorcito motorcito = Motorcito::Instance();

    motorcito.Init();

    motorcito.Run();
   
    motorcito.Exit();

}