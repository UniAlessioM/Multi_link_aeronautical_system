package multi_link_aeronautical_system;

simple LogicSingle
{
    parameters:
        int numAircraft = default(1);
        int numChannels = default(1);

    gates:
        input aircraftIn[numAircraft];
        output channelOut[numChannels];
}
