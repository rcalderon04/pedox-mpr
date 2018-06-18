function [ timeremaining SLPM_flow V_O2_Stp PTankVec pCurrent ] = TimePressureGauge_v1( Volume, Pressure, Time, PvectorLen, Pbackpressure )
% Inputs
% Volume (double): Volume of tank (m^3)
% Pressure (vector): Pressure readings from sensor (psia)
% Time (vector): Time stamp of when pressure readings occurred
% PvectorLen (double): Variable that allows programmer to chenge the length of the
% smapling pressure vector.  Must be an even number
% PBackPressure (double): Set regulator back pressure

% Outputs
% timeremaining (vector): How much time until the tank drains

% Constants
Tstp=298.15; %K
Ttank= 300; %K
Pstp= 101700%1.01325e5 %1e5; %pascals, (kg/m*s^2)
Pressure=Pressure.*6894.75728; %pascals
Pbackpressure=Pbackpressure.*6894.75728; %pascals
R=259.8125 %m^2/K*s^2
Cd=.752485615
A2=2.02683e-7

counter=1;
timeremaining=[];
V_O2_Stp=[];
SLPM_flow=[];
PTankVec=[];
pCurrent=[];

while counter < length(Pressure)-PvectorLen
    dPvec= [];
    dtvec=[];
    for i=counter:1:counter+PvectorLen
    
        dtveci=Time(i);
        dtvec=[dtvec dtveci];

        dPveci=Pressure(i);
        dPvec=[dPvec dPveci];
        
        if i== counter   + PvectorLen
            Ptank=Pressure(i);
            pCurrent=[pCurrent Ptank];
        end
        
    end

    dPdt=[];
    for i=2:length(dPvec)
        dPi=dPvec(i)-dPvec(i-1);
        dti=dtvec(i)-dtvec(i-1);

        dPdti=dPi/dti;

        dPdt=[dPdt dPdti];
    end
    
    %dPdt = diff(dPvec)/diff(dtvec)
    %dPdt_avg = mean(dPdt);
    
    dPdt_avg=sum(dPdt)/length(dPdt);
    
    if Ptank> Pbackpressure
%         dp/dt for 60 gallon fit:
%         SLPM_flowi=(0.1314*dPdt_avg)*-0.001; %m^3/min

%         dp/dt for keg fit:
          SLPM_flowi=(-0.0329*dPdt_avg)*0.001; %m^3/min

        V_O2_Stpi=((Ptank-Pbackpressure)*Volume*Tstp)/(Ttank*Pstp);
        timeremainingi=V_O2_Stpi/SLPM_flowi;

        SLPM_flow=[SLPM_flow SLPM_flowi];
        V_O2_Stp=[V_O2_Stp V_O2_Stpi];

%   Texp,lin.  Right now this only applies for calculations in the linear
%   region

        Vt2=((Pbackpressure-Pstp)*Volume*Tstp)/(Ttank*Pstp);
        mass=(Pbackpressure*Volume)/(R*Tstp);
        rho=mass/Volume;
        massflow=Cd*A2*sqrt(2*rho*(Pbackpressure-Pstp));
        VolFlow=massflow/rho;
        texp=(Vt2/VolFlow)/60; %minutes

        timeremainingi=timeremainingi +texp;
    else
        Vt2=((Ptank-Pstp)*Volume*Tstp)/(Ttank*Pstp);
        mass=(Ptank*Volume)/(R*Tstp);
        rho=mass/Volume;
        massflow=Cd*A2*sqrt(2*rho*(Ptank-Pstp));
        VolFlow=massflow/rho;
        texp=(Vt2/VolFlow)/60 %minutes

        timeremainingi=texp;
    end
    timeremaining=[timeremaining timeremainingi];
    PTankVec=[PTankVec Ptank];
    
    counter=counter+1;

end


initialtimeremaining=timeremaining(i) ;
    
end

