function [ time, pressure, TimeDeadPercentage, Timeoff, Timeon, OutageZero, TotalOutage, flowArrayDrain,timeDrain,timeFilling] = FillDrainFunction_v2( varargin)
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
%OutageZero: The amount of times the reservoir runs out of oxygen
%TotalOutage: The total amount of times the reservoir is off
%% INPUT parser
persistent p;
if isempty(p)
    p = inputParser;
   
    
    addParameter(p,'Volume',.302833);
    addParameter(p,'Flow',5);
    addParameter(p,'PHighInput',44.7);
    addParameter(p,'Temperature',295);
    addParameter(p,'BackPressurePSIA',16.7);
    addParameter(p,'Powercycle',[1,1]);
    addParameter(p,'initialPressure',14.54);
    
    p.KeepUnmatched = true;
    
end
% Parse Inputs
parse(p,varargin{:})

% Store the inputs in local names
Volume = p.Results.Volume;
Flow =  p.Results.Flow;
PHighInput = p.Results.PHighInput;
Temperature = p.Results.Temperature;
BackPressurePSIA = p.Results.BackPressurePSIA;
Powercycle = p.Results.Powercycle;
initialPressure = p.Results.initialPressure;

if (initialPressure <= 14.54)
    initialPressure = 14.54;
end

initialPressure = initialPressure./14.68.*101325;
%%
    


% Power cycle is binary on off in first column, time (in hours in second
% column)
powerstate=Powercycle(:,1);
timeofpower=Powercycle(:,2);

R=259.8125; %m^2/(K*s^2)
T=Temperature ;%K
V= Volume; %m^3
flow=Flow; %SLPM, used for drain rate when limited by the regulator

% Pressure input in psia
plowpsia=14.54; %psia
phighpsia=PHighInput ;%psia
backpressurepsia=BackPressurePSIA;%psia

% Convert psia to pascals
plow=plowpsia./14.68.*101325; %pascals
phigh=phighpsia./14.68.*101325; %pascals
backpressure=backpressurepsia./14.68.*101325; %pascals

% For Fill cycle
d=0.000508 ;%m, assuming 0.02" orifice
D=0.003175; %m, assuming 0.125" ID tubing
Beta=d./D ;
A2=pi.*(d^2)./4 ;%m^2 
% Cd=.645 % 0.5985257 % 0.75223963501067  %0.765411416279479
% C=Cd/sqrt(1-(Beta^4))

%Constants
pressure=[];
flowArrayDrain=[];
timeDrain=[];
timeFilling=[];
fillArray=[];
drainArray=[];
powerArray = [];

tCount=0;
fCount=0;

timestep=4;
first=1;
P=initialPressure;
mdotc=[];
mgained=[];
Timeoff=0;
timedead=0;
Timeon=0;
OutageZero=0;
TotalOutage=0;
secondzero=1;
firstzero=1;

for i=1:length(powerstate) %determines # of loops and whether powered on or off
    time=timeofpower(i).*3600; %s, length of cycle
    if powerstate(i)==1 %power on
        firstzero=1;
        secondzero=1;
        counter=4;
        if first==1 %if first loop
            %P=plow;
            first=0;
            mcurrent=(P.*V)./(R*T);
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
                %timeFilling = [timeFilling,sum(timeFilling)+timestep];
                
                if (P + 1378.95 < phigh)
                    tCount = tCount + timestep;
                    timeFilling(end+1) = tCount;
                end
                
                counter=counter+timestep;
                pressure=[pressure P];
                Timeon=Timeon+timestep;
           
            else %ensures that phigh is maintained once it is reached
                P=phigh;
                pressure=[pressure P];
                counter=counter+timestep;
                Timeon=Timeon+timestep;
            end
            fillArray = [fillArray,1];
            drainArray = [drainArray,0];
            powerArray = [powerArray,1];
        end
        
    else %Power off 
        counter=timestep;
%       Coefficient of discharge for regulator
        Cd= 1.2; %0.75223963501067;
        C=Cd/sqrt(1-(Beta^4));
        if first ==1
            %P=phigh;
            first=0;
            %mcurrent=(phigh.*V)./(R*T);
            mcurrent=(P.*V)./(R*T);
            Timeoff=Timeoff+timestep;
        end
        
        while counter <= time
            if P > backpressure
                if secondzero==1
                    secondzero=0;
                    TotalOutage=TotalOutage+1;
                end
                Ptcon=P./101325*14.68;
                LPM=(flow)/((294.26./T)*(Ptcon/14.68));
                LPM=LPM*10^-3./60;
                rho=P./(R.*T);
                mlost=LPM.*rho.*timestep;
                mcurrent=mcurrent-mlost;
                P=mcurrent.*R.*T./V;
                
                fCount = fCount + timestep;
                
                flowArrayDrain = [flowArrayDrain,flow];
                timeDrain(end+1) = fCount;
                fillArray = [fillArray,0];
                drainArray = [drainArray,1];
            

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

                % m^3/s --> L/m
                LPM = (mdot/rho) *60000;
                if (LPM > flow)
                    LPM = flow;
                end
                
                fCount = fCount + timestep;
                flowArrayDrain = [flowArrayDrain,LPM];
                timeDrain(end+1) = fCount;
                fillArray = [fillArray,0];
                drainArray = [drainArray,1];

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
                
                timedead=timedead+timestep;
             
                fillArray = [fillArray,0];
                drainArray = [drainArray,0];
            end
            
            powerArray = [powerArray,0];
            
            pressure=[pressure P];
            counter=counter+timestep;
            Timeoff=Timeoff+timestep;
                
        end
    end
    
    
    
end

TimeDeadPercentage=timedead/Timeoff;

xaxis=1:1:length(pressure);
xaxis=xaxis.*4;
xaxis=xaxis./3600;
time=xaxis;

end

