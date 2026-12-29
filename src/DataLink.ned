package multi_link_aeronautical_system;

simple DataLink
{
    parameters:
        double C @unit(bps) = default(1Mbps);
        volatile double distTime @unit(s);
        int L @unit(b);

    gates:
        input packetIn;
        output packetToGS;
}
