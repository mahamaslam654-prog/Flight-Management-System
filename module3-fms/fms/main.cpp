#include "FlightSystem.h"

int main() {
    FlightSystem system("flights.txt", "routes.txt");
    system.run();
    return 0;
}
