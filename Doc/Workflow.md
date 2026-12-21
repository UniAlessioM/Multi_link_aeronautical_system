# Objectives and KPIs

## Objective 
> Determine, by simulation, which of policies "_Single-path trasmission_" and "_Multi-path trasmission_" is better. For scenarios that vary in $N \in \{5,10,50\}$ number of planes and $K \in \{5,10,50\}$ number of channels; since delay is critical for aeronautical communication. Policy A is better than B if its mean delay is lower, with non-overlapping confidence intervals ($95^{th}$ percentile) under stability ($\rho < 1$).

## KPIs
> Rememeber by assignment *Evaluate at least the end-to-end delay of messages*
* **Mean end-to-end delay (overall and per plane)**  [95th percentile]
* Mean across planes of the delay standard deviation [95th percentile]
* Mean throughput per plane                          [95th percentile]

# Modeling and evaluation

## Modeling
> Given the assumption:
> * No lost packet $\Rightarrow$ Error probability is negligeble
> * No variance in the link $\Rightarrow$ Assumed ideal channel condition and negligeble variance in distance
> * Independece between $T$ and $D$

```mermaid
graph LR

    DecisionRule["Decision Rule"]
    subgraph Planes["Planes"]
        direction LR
        MorePlanes["..."] --> DecisionRule
        PlaneN["Plane N"] --> DecisionRule
        Plane1["Plane 1"] --> DecisionRule
    end

    subgraph Channels["Channels"]
        direction LR
        DecisionRule --> Channel1["Channel 1"]
        DecisionRule --> MoreChannel["..."]
        DecisionRule --> ChannelK["Channel K"]
    end
    Channel1 --> GroundTower["Ground Tower"]
    MoreChannel --> GroundTower
    ChannelK --> GroundTower
```

## Evaluation

We based the sistem on the Areonautical comunication on the ACARS (_Aircraft Communication Addressing and Reporting System_), mostly considering only the ATC (_Air Trafic Control_) messages, that are based on the ARINC 623 textbase protocol. I order to extend in too many details, we consider that this protocol adds 38 charaters of preable (CRC, AKC, ect...) and a maximum of 220 message charactes, We set the $L$ of the sistem based on an assumption that we trasmit 90 message char, and this is traslated in 1024 bits. So given ideal channel condition, and that most comunication happen in LoS codition we have assumed the trasmitted bit probability as $P_b = 10^{-6}$ so considering independent bit error probability the probabiity of reciving a wrong message is:
$$
    P_{1024} = 1 - (1 - 10^{-6})^{1024} \approx 0.0102 \Rightarrow 1.02%
$$
Althow we have a 16bit crc, under the ED-89A we can only detect errors, up to 3 bit, so the packet probabilty can be aprozimated:
$$
    P_{Pkt:1024} \approx \binom{1024}{4} (10^{-6})^{4} (1-10^{-6})^{1020} \approx 4.508 \cdot 10^{-10}
$$
So we can assume no errors are recived but we have to model the retrasmission of the pakets.

# Defining factors

## Factors
* N : Aircraft Number, \{5,10,50\}
* K : Channels, \{5,10,50\}

## Parameters
* L : Packet Size \{1024\}
* C : Data Link Bandwidth \{512[B/s]\} (?)
-- RANDOM VARIABLEs CHARACTERISTICS
* T : Inter Packet Time (eg Reciprocal of Packet Arrival Rate) (exp) \{[s]\}
* D : Overhead Delay (exp|log-normal) \{[s]\}

# Implementation and verification

# Calibration

# Design of experiment

# Running Simulation

# Data Analysis