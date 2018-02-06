function [ time, pressure, TimeDeadPercentage, Timeoff, Timeon, OutageZero TotalOutage, dPdt] = FillDrainFunction( Volume, Flow, PHighInput, Temperature, BackPressurePSIA, Powercycle)
% Inputs:
% Volume (scalar): Volume of reservoir (m^3)
% Flow (scalar): Mass flow out of reservoir (SLPM)
% PHighInput (scalar): Max pressure reservoir will see (psia)
% Temperature (scalar): Temperature of environment (K)
% BackPressurePSIA (scalar): Back pressure of the regulator (psia)
% Powercycle (n x 2 vector): 2 column vector where first col determines whether the
% system is on or off (1 or 0).  Second col is the associated time for each
% cycle (in hours).

% Outputs:
% Time: Time vector in hours for pressure data
% pressure: Pressure vector in pascals of the pressure in the reservoir
%TimeDeadPercentage: Percentage, in decimal form, of the amount of time the
%reservoir is empty during an outage.
%Timeoff: The amount of time in seconds the power is off
%Timeon: The amount of time in seconds the power in on
%OutageZero: The amount of outages where the reservoir is empty
%TotalOutage: The total amount of power outages there are
%dPdt: derivative of pressure vector to assist in making a estimation of
%time left based only on pressure


% Power cycle is binary on off in first column, time (in hours in second
% column)
powerstate=Powercycle(:,1);
timeofpower=Powercycle(:,2);

R=259.8125; %m^2/(K*s^2)
T=Temperature ;%K
V= Volume; %m^3
flow=Flow; %SLPM, used for drain rate when limited by the regulator

% Pressure input in psia
plowpsia=14.696; %psia
phighpsia=PHighInput ;%psia
backpressurepsia=BackPressurePSIA;%psia

% Convert psia to pascals
plow=plowpsia.*6894.757; %pascals
phigh=phighpsia.*6894.757; %pascals
backpressure=backpressurepsia.*6894.757; %pascals

% For Fill cycle
d=0.000508 ;%m, assuming 0.02" orifice
D=0.003175; %m, assuming 0.125" ID tubing
Beta=d./D ;
A2=pi.*(d^2)./4 ;%m^2 

% Cd=.645 % 0.5985257 % 0.75223963501067  %0.765411416279479
% C=Cd/sqrt(1-(Beta^4))

%Vectors and doubles for tracking
pressure=[];    %Pressure vector to populate in loop
timestep=4;     %Variable timestep
first=1;        %Indicates if this is the first power state being seen by model
Timeoff=0;      %Double to count the amount of time the power is out
timedead=0;     %Double to count the amount of time the reservoir is empty
Timeon=0;       %Double to count the amount of time the concentrator is on
OutageZero=0;   %Double to count the number of outages that occur where the reservoir is empty
TotalOutage=0;  %Double to count the total number of outages for a power cycle
secondzero=1;   %Variables to initialize power outages in powerstate off loop
firstzero=1;    %Variable to initialize power outages in powerstate off loop

for i=1:length(powerstate) %determines # of loops and whether powered on or off
    time=timeofpower(i).*3600; %s, length of cycle
    if powerstate(i)==1 %power on
        firstzero=1;
        secondzero=1;
        counter=4;
        if first==1 %if first power state, gives initial position
            P=plow;
            first=0;
            mcurrent=(plow.*V)./(R*T);
            Timeon=Timeon+timestep;
        end  
        
        %Coefficient of discharge for orifice
        Cd=.645; %Empirically deteremined for orifice 
        C=Cd/sqrt(1-(Beta^4));
        
        while counter <= time
%           Finding pressure gain for every time step until p=phigh
            if P < phigh
                rho=(phigh)./(R*T); %density
                mdotout=(C.*A2.*sqrt(2.*P)); %massflow out of tank
                mloss=mdotout.*timestep.*.1; %mass lost for 10% of timestep
                mdot=(C.*A2.*sqrt(2.*rho.*(phigh-P))); %mass flow rate in, due to relative pressure
                mgain=mdot.*timestep; %mass gain from mdot
                mcurrent=mcurrent+mgain-mloss; %current mass value
                P=(mcurrent*R*T)/V; %get pressure value from mass
                
%               Increases counter and builds pressure vector
                counter=counter+timestep;
                pressure=[pressure P];
                Timeon=Timeon+timestep;
           
            else %ensures that phigh is maintained once it is reached
                P=phigh;
                pressure=[pressure P];
                counter=counter+timestep;
                Timeon=Timeon+timestep;
            end
        
        end
        
    else %Power off 
        counter=timestep;
%       Coefficient of discharge for regulator
        Cd= 0.75223963501067;
        C=Cd/sqrt(1-(Beta^4));
        if first ==1 %Gives an initializing pressure if first power state is off
            P=phigh;
            first=0;
            mcurrent=(phigh.*V)./(R*T);
            Timeoff=Timeoff+timestep;
        end
        
        while counter <= time
            if P > backpressure
                if secondzero==1
                    secondzero=0;
                    TotalOutage=TotalOutage+1;
                end
                Ptcon=P.*0.0001450377;
                LPM=(flow)/((294.26./T)*(Ptcon/14.68));
                LPM=LPM*10^-3./60;
                rho=P./(R.*T);
                mlost=LPM.*rho.*timestep;
                mcurrent=mcurrent-mlost;
                P=mcurrent.*R.*T./V;

                pressure=[pressure P];
                counter=counter+timestep;
                Timeoff=Timeoff+timestep;
                

            elseif P <= backpressure & P > plow
                if secondzero==1
                    secondzero=0;
                    TotalOutage=TotalOutage+1;
                end
                rho=mcurrent./V;
                mdot=C.*A2.*sqrt(2.*rho.*(P-plow));
                mlost=mdot.*timestep;
                mcurrent=mcurrent-mlost;
                P=(mcurrent*R*T)/V;

                pressure=[pressure P];
                counter=counter+timestep;
                Timeoff=Timeoff+timestep;

            else
                if firstzero==1
                    OutageZero=OutageZero +1;
                    firstzero=0;
                end
                if secondzero==1
                    secondzero=0;
                    TotalOutage=TotalOutage+1;
                end   
                P=plow;
                pressure=[pressure P];
                counter=counter+timestep;
                Timeoff=Timeoff+timestep;
                timedead=timedead+timestep;
             
            end
        end
    end
    
    
    
end

TimeDeadPercentage=timedead/Timeoff

xaxis=1:1:length(pressure);
xaxis=xaxis.*4;
xaxis=xaxis./3600;
time=xaxis;

dPdt=[] 
for i = 2:length(pressure)
    dPdti=(pressure(i)-pressure(i-1))/timestep;
    dPdt=[dPdt dPdti];
end

end


