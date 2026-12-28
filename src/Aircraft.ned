package simulation;

simple Aircraft
{
    parameters:
        double T @unit(s) = default(0.2); //Inter Packet Time
        int L;

    gates:
        output packetOut; 
}
