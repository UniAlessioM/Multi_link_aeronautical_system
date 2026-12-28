package simulation;

simple Logica
{
    parameters:
        int numAircraft;
        int numChannels;

    gates:
        input aircraftIn[numAircraft];
        output  channelOut[numChannels];
}
