package multi_link_aeronautical_system;

simple DataLink
{
    parameters:
        double C @unit(bps) = default(1Mbps);
        double D @unit(ms) = default(3ms);
        int L @unit(b);

    gates:
        input packetIn;
        output packetToGS;
}
