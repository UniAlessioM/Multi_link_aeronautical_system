# Objectives and KPIs

## Objective 
> Determine, by simulation and by the 14/01/27, which of policies "_Single-path trasmission_" and "_Multi-path trasmission_" is better. For scenarios that vary in $N \in \{1,5,10,50\}$ number of planes and $K \in \{1,5,10,50\}$ number of channels; since delay is critical for aeronautical communication. Policy A is better than B if its mean delay is lower, with non-overlapping confidence intervals, but having the same mean throughput.

## KPIs
> Rmemeber by assignment *Evaluate at least the end-to-end delay of messages*
* **Mean end-to-end delay (overall and per plane)**  [95th percentile]
* Mean across planes of the delay standard deviation [95th percentile]
* Mean throughput per plane                          [95th percentile]
* Mean Data Link queue size                          [95th percentile]

# Modeling and evaluation

* > Since is quite hard to imagine radio-links storing packets in queue, we can consider Data Link modeling as the hw/sw chain to receive the L byte long packet **at Ground Station**
    >> queue located on Ground Station with a service center working at nominal link bandwidth (to discuss!)
* Per-Plane evaluation requires flow-tagging (need to store sender id on reception)

# Defining factors

## Factors
* N : Aircraft Number, \{1,5,10,50\}
* K : Channels, \{1,5,10,50\}
* \+ (?)

## Parameters
* L : Packet Size \{1[kB]\} (?)
* C : Data Link Bandwidth \{512[B/s]\} (?)
-- RANDOM VARIABLEs CHARACTERISTICS
* T : Inter Packet Time (eg Reciprocal of Packet Arrival Rate) (exp) \{[s]\}
* D : Overhead Delay (exp|log-normal) \{[s]\}

# Implementation and verification

# Calibration

# Design of experiment

# Running Simulation

# Data Analysis