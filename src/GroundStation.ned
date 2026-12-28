package simulation;

simple GroundStation
{
    parameters:
        int K;	//Number of available Data Links ?is this really the right place?
        
    gates:
        input receiver[K] @directIn; //Each receiver represent a Data Link (channel resources + hw/sw queue processing transmission)

}
