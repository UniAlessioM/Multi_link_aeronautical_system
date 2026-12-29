package multi_link_aeronautical_system.simulations;


import multi_link_aeronautical_system.Aircraft;
import multi_link_aeronautical_system.GroundStation;
import multi_link_aeronautical_system.DataLink;
import multi_link_aeronautical_system.LogicSingle;

network multi_link_aeronautical_system_single
{
    parameters:
        int K = default(1);
        int N = default(1);
        int L @unit(b) = default(112b);

        @display("bgb=510,292");

    submodules:
        aircraft[N]: Aircraft {
            id = index;
            L = parent.L;
            @display("p=59,140");
        }

        logic: LogicSingle {
            N = parent.N;
            K = parent.K;
            @display("p=173,140");
        }

        dataLink[K]: DataLink {
            L = parent.L;
            @display("p=312,140");
        }

        groundStation: GroundStation {
            K = parent.K;
            L = parent.L;
            @display("p=449,140");
        }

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
