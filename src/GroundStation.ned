package simulation;

simple GroundStation
{
    parameters:
        int K;
        
    gates:
        input receiver[K] @directIn; //Each receiver represent a Data Link (channel resources + hw/sw queue processing transmission)
        input packetIn;
}
