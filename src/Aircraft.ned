package simulation;

simple Aircraft
{
    parameters:
        int L @unit(b) = default(112); // Packet Size
        double T @unit(s) = default(0.2); //Inter Packet Time

    gates:
        output packetOut; 
}
