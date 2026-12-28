package simulation;

simple DataLink
{
    parameters:
        double C @unit(bps) = default(1Mbps);
        double D @unit(ms) = default(3ms);
        int L;

    gates:
        input packetIn; 
        output packetToGS;
}
