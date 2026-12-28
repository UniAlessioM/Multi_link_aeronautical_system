package multi_link_aeronautical_system.simulations;


import multi_link_aeronautical_system.Aircraft;
import multi_link_aeronautical_system.GroundStation;
import multi_link_aeronautical_system.DataLink;
import multi_link_aeronautical_system.LogicSingle;

network multi_link_aeronautical_system
{
    parameters:
        int K = default(1);
        int N = default(1);
        int L @unit(b) = default(112b);

    submodules:
        aircraft[N]: Aircraft{
            L = parent.L;
        };

        logic : LogicSingle {
            numAircraft = parent.N;
            numChannels = parent.K;
        };

        dataLink[K] : DataLink{
            L = parent.L;
        };

        groundStation : GroundStation{
            K = parent.K;
            L = parent.L;
        };

    connections:
        for i=0..N-1 {
            aircraft[i].packetOut --> logic.aircraftIn[i];
        }

        for j=0..K-1 {
            logic.channelOut[j] --> dataLink[j].packetIn;
        }

        for z=0..K-1 {
            dataLink[z].packetToGS --> groundStation.packetIn[z];
        }
}
