package simulation.simulations;

import simulation.Aircraft;
import simulation.GroundStation;

network Simulation
{
    parameters: 
        int K = default(1); 
        int N = default(1);
    
    submodules:
        aircraft[N]: Aircraft;

        logic : Logica {
            numAircraft = parent.N;
            numChannels = parent.K;
        }

        dataLink[K] : DataLink;

    connections:
        for i=0..n-1 { 
            aircraft[i].packetOut --> logic.aircraftIn[i]; 
        }

        for j=0..k-1 {
            logic.channelOut[j] --> dataLink[j].packetIn;
        }

}
