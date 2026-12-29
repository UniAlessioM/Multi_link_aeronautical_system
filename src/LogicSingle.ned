package multi_link_aeronautical_system;

simple LogicSingle
{
    parameters:
        int N = default(1);
        int K = default(1);

    gates:
        input aircraftIn[N];
        output channelOut[K];
}
