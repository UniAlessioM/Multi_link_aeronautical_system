package simulation;

simple LogicSingle
{
    parameters:
        int numAircraft;
        int numChannels;

    gates:
        input aircraftIn[numAircraft];
        output channelOut[numChannels];
}
