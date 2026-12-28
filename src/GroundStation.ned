package multi_link_aeronautical_system;

simple GroundStation
{
    parameters:
        int K;
        int L;

    gates:
        input packetIn[K]; //Each receiver represent a Data Link (channel resources + hw/sw queue processing transmission)
}
