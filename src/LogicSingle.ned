package multi_link_aeronautical_system;

simple LogicSingle
{
    parameters:
        int numAircraft;
        int numChannels;

    gates:
        input aircraftIn[numAircraft];
        output channelOut[numChannels];
}
