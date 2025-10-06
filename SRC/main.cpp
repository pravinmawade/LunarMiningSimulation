#include <getopt.h>
#include <iostream>
#include <unistd.h> 
#include <cstdlib>
#include <csignal>
#include "MiningSimulator.h"

using namespace std;

void signal_handler(int signal)
{
    cout << "signal received " << signal << endl; 
    StopSimulator();
}

void Help()
{
    cout << "Simulator requires argments:\n";
    cout << "\tm: Number of Unload Stations\n";
    cout << "\tn: Number of Trucks\n";
    cout << "\tt: Simulation speed (1-100 in percent)\n";
    cout << "\th: Help\n";

    return;
}

bool parse_args(int argc, char *argv[], int &noOfTrucks, int &noOfStations, int &simSpeed)
{
    int c = 0;

    while ((c = getopt (argc, argv, "t:m:n:h")) != -1)
    {
        switch (c)
        {
        case 'm': 
            noOfStations = std::atoi(optarg);
            cout << "noOfStations = " << noOfStations << endl;
            break;
        case 'n':
            noOfTrucks = std::atoi(optarg);
            cout << "noOfTrucks = " << noOfTrucks << endl;
            break;
        case 't':
            simSpeed = std::atoi(optarg);
            cout << "Simulation speed = " << simSpeed << endl;
            break;
        case 'h':
        default:
            Help();
            return false;
        }
    }
    if( noOfTrucks <= 0 || noOfStations <= 0 ) {
        cout << "Simulator arguments not set\n";
        Help();
        return false;
    }
    if( simSpeed < 1 || simSpeed > 100 ) {
        cout << "Invalid simulator speed. Set to 100%. \n";
        simSpeed = 100;
    }

    return true;
}

int main(int argc, char *argv[])
{
    int noOfTrucks = 0, noOfStations = 0, simSpeed = 0;

    if( !parse_args(argc, argv, noOfTrucks, noOfStations, simSpeed) )
        return 0;

    // Install a signal handler
    std::signal(SIGINT, signal_handler);
    std::signal(SIGABRT, signal_handler);

    MiningSimulator Simulator;

    Simulator.Run(noOfTrucks, noOfStations, simSpeed);

    return 0;
}
