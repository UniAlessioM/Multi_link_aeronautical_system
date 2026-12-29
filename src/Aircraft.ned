package multi_link_aeronautical_system;

simple Aircraft
{
    parameters:
        double T @unit(s) = default(0.2s); //Inter Packet Time
        int L @unit(b);

        int id = default(-1);

    gates:
        output packetOut;
}
