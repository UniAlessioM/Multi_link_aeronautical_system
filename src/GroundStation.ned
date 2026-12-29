package multi_link_aeronautical_system;

simple GroundStation
{
    parameters:
        int K = default(1);
        int N = default(1);
        int L @unit(b);

    gates:
        input packetIn[K];
}
