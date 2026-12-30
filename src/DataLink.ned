package multi_link_aeronautical_system;

simple DataLink
{
    parameters:
        double C @unit(bps) = default(1Mbps);
        volatile double distTime @unit(s);
        int L @unit(b);

		@signal[queue](type=long);
		@statistic[queue](title="Queue length"; record=timeavg,max,vector; interpolationmode=sample-hold);

    gates:
        input packetIn;
        output packetToGS;
}
