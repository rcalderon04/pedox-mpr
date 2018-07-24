function [ time, pressure, TimeDeadPercentage, Timeoff, Timeon, OutageZero, TotalOutage, flowArrayDrain,timeDrain,timeFilling,stateArray] = FillDrainFunction_v4( varargin)

% TODO *******************************************************************
% This is still based on LPR, where filling is at 5LPM (all the time). Right now, the sytem 
% does not include PATIENT FLOW outlet during FILLING (ie. need to subtract 
% output from input). Current model runs have only included FLOWS up to 5LPM,
% so we are under estimating performance.
% We need to change system to account for different input FLOW RATES and subtract
% output flow rates during filling. This will provide a better model 
% estimation.
% ************************************************************************


%   oxygenOutageArray = Oxygen outage, includes any pressure under
%   REGULATOR SETTING (cannot maintain accurate flow rate with out of
%   specfication pressure to regulator)
%
%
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
   
    
    addParameter(p,'Volume',.302833);           % m^3
    addParameter(p,'Flow',5);
    addParameter(p,'PHighInput',44.7);
    addParameter(p,'Temperature',295);
    addParameter(p,'BackPressurePSIA',16.7);
    addParameter(p,'Powercycle',[1,1]);     
    addParameter(p,'initialPressure',14.54);    % PSI
    addParameter(p,'concentratorFlowRate',10);  %LPM
    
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
concentratorFlowRate = p.Results.concentratorFlowRate;

if (initialPressure <= 14.54)
    initialPressure = 14.54;
end

initialPressure = initialPressure./14.68.*101325; % PASCAL
%%
    


% Power cycle is binary on off in first column, time (in hours in second
% column)
powerstate=Powercycle(:,1);
timeofpower=Powercycle(:,2);

oxygenMass = 16;    % 1 mole of oxygen
R=259.8125; %m^2/(K*s^2)
gasCons = 0.082057; % L atm / mol K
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
oxygenOutageArray = [];

tCount=0;
fCount=0;

timestep=60;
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

%% set initial conditions----
mcurrent=(P.*V)./(R*T);

ss = size(Powercycle,1);
fillArray = zeros(1,ss);
drainArray = zeros(1,ss);
powerArray = zeros(1,ss);
oxygenOutageArray = zeros(1,ss);
pressure = zeros(1,ss);


try

for i=1:length(Powercycle(:,1))    
    timestep = Powercycle(i,2) * 3600;
    if Powercycle(i,1)
        
        % POWER ON
        %Coefficient of discharge for orifice
        Cd=.645; %Empirically deteremined for orifice
        C=Cd/sqrt(1-(Beta^4));
        Timeon=Timeon+timestep;
        
        if P + 1378.95 < phigh
            % account for internal losses
            mloss = 0;
            
            % FILL rate = (concentrator FLOW - Patient FLOW)
            mdot = ((oxygenMass * (P/101325)) / (gasCons * T)) * (concentratorFlowRate - flow); % g/min
            mgain = (mdot/60) * timestep; % g
            mcurrent = mcurrent + mgain/1000 - mloss; % kg
            P = ((mcurrent) * R*T) / V;    % J/m^3 = Pa
            
            tCount = tCount + timestep;
            timeFilling(end+1) = tCount;
            fillArray(i) = 1;
            %fillArray = [fillArray,1];
            
        else %ensures that phigh is maintained once it is reached
            %P=phigh;
            fillArray(i) = 0;
            %fillArray = [fillArray,0];
        end
        %fillArray = [fillArray,1];
        drainArray(i) = 0;
        powerArray(i) = 1;
        oxygenOutageArray(i) = 0;
        pressure(i) = P;
        
%         drainArray = [drainArray,0];
%         powerArray = [powerArray,1];
%         oxygenOutageArray = [oxygenOutageArray,0];
%         
%         pressure=[pressure P];
        Timeon=Timeon+timestep;
        
    else
        % POWER OFF
        % Coefficient of discharge for regulator
        Cd= 1.2; %0.75223963501067;
        C=Cd/sqrt(1-(Beta^4));
        Timeoff=Timeoff+timestep;
        if P > backpressure
            if secondzero==1
                secondzero=0;
                TotalOutage=TotalOutage+1;
            end
            Ptcon=P./101325*14.68;      % psia
            LPM=(flow)/((294.26./T)*(Ptcon/14.68)); % Volumetric L/min
            LPM=LPM*10^-3./60;  % m^3 / s
            rho=P./(R.*T);      % kg / m^3
            mlost=LPM.*rho.*timestep;   %kg
            mcurrent=mcurrent-mlost;
            P=mcurrent.*R.*T./V;
            
            fCount = fCount + timestep;
            
            flowArrayDrain = [flowArrayDrain,flow];
            timeDrain(end+1) = fCount;
            drainArray(i) = 1;
            oxygenOutageArray(i) = 0;
            %drainArray = [drainArray,1];
            %oxygenOutageArray = [oxygenOutageArray,0];
            
        elseif P <= backpressure & P > plow
            % pressure is between REGULATOR SETTING and EMPTY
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
            
            drainArray(i) = 1;
            %drainArray = [drainArray,1];
            
            %
            oxygenOutageArray(i) = 1;
            %oxygenOutageArray = [oxygenOutageArray,1];
            
        else
%             % TANK IS EMPTY
%             
%             if firstzero==1
%                 OutageZero=OutageZero +1;
%                 firstzero=0;
%             end
%             if secondzero==1
%                 secondzero=0;
%                 TotalOutage=TotalOutage+1;
%             end
            P=plow;
            
            timedead=timedead+timestep;
            
            %drainArray = [drainArray,0];
            drainArray(i) = 0;
            oxygenOutageArray(i) = 1;

           %oxygenOutageArray = [oxygenOutageArray,1];
        end
        
        
        powerArray(i) = 0;
        fillArray(i) = 0;
        pressure(i) = P;
%         fillArray = [fillArray,0];
%         powerArray = [powerArray,0];
%         
%         
%         pressure=[pressure P];
        Timeoff=Timeoff+timestep;
    end
end
catch ME
    disp(ME);
    
end
%%

%% OLD
% for i=1:length(powerstate) %determines # of loops and whether powered on or off
%     time=timeofpower(i).*3600; %s, length of cycle
%     if powerstate(i)==1 %power on
%         firstzero=1;
%         secondzero=1;
%         counter=timestep;
%         if first==1 %if first loop
%             %P=plow;
%             first=0;
%             mcurrent=(P.*V)./(R*T);
%             Timeon=Timeon+timestep;
%         end  
%         
%         %Coefficient of discharge for orifice
%         Cd=.645; %Empirically deteremined for orifice 
%         C=Cd/sqrt(1-(Beta^4));
%         
%         while counter <= time
% %           Finding pressure gain for every time step until p=phigh
%             %if P < phigh
%             if P + 1378.95 < phigh
%                 
%                 % account for internal losses
%                 mloss = 0; 
%                 
%                 % FILL rate = (concentrator FLOW - Patient FLOW)
%                 mdot = ((oxygenMass * (P/101325)) / (gasCons * T)) * (concentratorFlowRate - flow); % g/min
%                 mgain = (mdot/60) * timestep; % g
%                 mcurrent = mcurrent + mgain/1000 - mloss; % kg
%                 P = ((mcurrent) * R*T) / V;    % J/m^3 = Pa
% %                 
% %                 
% %                 rho=(phigh)./(R*T); %density
% %                 mdotout=(C.*A2.*sqrt(2.*P)); %massflow out of tank
% %                 mloss=mdotout.*timestep.*.1; %mass lost for 10% of timestep
% %                 mdot=(C.*A2.*sqrt(2.*rho.*(phigh-P))); %mass flow rate in, due to relative pressure
% %                 mgain=mdot.*timestep; %mass gain from mdot
% %                 mcurrent=mcurrent+mgain-mloss; %current mass value
% %                 P=(mcurrent*R*T)/V; %get pressure value from mass
%                 
% %               Increases counter and builds pressure vector
%                 %timeFilling = [timeFilling,sum(timeFilling)+timestep];
%                 
% %                 if (P + 1378.95 < phigh)
% %                     tCount = tCount + timestep;
% %                     timeFilling(end+1) = tCount;
% %                     fillArray = [fillArray,1];
% %                 else
% %                     % reservoir full
% %                     fillArray = [fillArray,0];
% %                 end
% 
%                 tCount = tCount + timestep;
%                 timeFilling(end+1) = tCount;
%                 fillArray = [fillArray,1];
%            
%             else %ensures that phigh is maintained once it is reached
%                 %P=phigh;
%                 fillArray = [fillArray,0];
%             end
%             %fillArray = [fillArray,1];
%             drainArray = [drainArray,0];
%             powerArray = [powerArray,1];
%             oxygenOutageArray = [oxygenOutageArray,0];
%             
%             counter=counter+timestep;
%             pressure=[pressure P];
%             Timeon=Timeon+timestep;
%         end
%         
%     else %Power off 
%         counter=timestep;
% %       Coefficient of discharge for regulator
%         Cd= 1.2; %0.75223963501067;
%         C=Cd/sqrt(1-(Beta^4));
%         if first ==1
%             %P=phigh;
%             first=0;
%             %mcurrent=(phigh.*V)./(R*T);
%             mcurrent=(P.*V)./(R*T);
%             Timeoff=Timeoff+timestep;
%         end
%         
%         while counter <= time
%             if P > backpressure
%                 if secondzero==1
%                     secondzero=0;
%                     TotalOutage=TotalOutage+1;
%                 end
%                 Ptcon=P./101325*14.68;      % psia
%                 LPM=(flow)/((294.26./T)*(Ptcon/14.68)); % Volumetric L/min
%                 LPM=LPM*10^-3./60;  % m^3 / s
%                 rho=P./(R.*T);      % kg / m^3
%                 mlost=LPM.*rho.*timestep;   %kg
%                 mcurrent=mcurrent-mlost; 
%                 P=mcurrent.*R.*T./V;
%                 
%                 fCount = fCount + timestep;
%                 
%                 flowArrayDrain = [flowArrayDrain,flow];
%                 timeDrain(end+1) = fCount;
%                 drainArray = [drainArray,1];
%                 oxygenOutageArray = [oxygenOutageArray,0];
% 
%             elseif P <= backpressure & P > plow
%                 % pressure is between REGULATOR SETTING and EMPTY
%                 if secondzero==1
%                     secondzero=0;
%                     TotalOutage=TotalOutage+1;
%                 end
%                 rho=mcurrent./V;
%                 mdot=C.*A2.*sqrt(2.*rho.*(P-plow));
%                 mlost=mdot.*timestep;
%                 mcurrent=mcurrent-mlost;
%                 P=(mcurrent*R*T)/V;
% 
%                 % m^3/s --> L/m
%                 LPM = (mdot/rho) *60000;
%                 if (LPM > flow)
%                     LPM = flow;
%                 end
%                 
%                 fCount = fCount + timestep;
%                 flowArrayDrain = [flowArrayDrain,LPM];
%                 timeDrain(end+1) = fCount;
%                 
%                 drainArray = [drainArray,1];
%                 
%                 %
%                 oxygenOutageArray = [oxygenOutageArray,1];
%                 
%             else
%                 % TANK IS EMPTY
%                 
%                 if firstzero==1
%                     OutageZero=OutageZero +1;
%                     firstzero=0;
%                 end
%                 if secondzero==1
%                     secondzero=0;
%                     TotalOutage=TotalOutage+1;
%                 end   
%                 P=plow;
%                 
%                 timedead=timedead+timestep;
%              
%                 drainArray = [drainArray,0];
%                 
%                 oxygenOutageArray = [oxygenOutageArray,1];
%             end
%             
%             fillArray = [fillArray,0];
%             powerArray = [powerArray,0];
%             
%             
%             pressure=[pressure P];
%             counter=counter+timestep;
%             Timeoff=Timeoff+timestep;
%                 
%         end
%     end
% end
%%
TimeDeadPercentage=timedead/Timeoff;

stateArray = [powerArray;fillArray;drainArray;oxygenOutageArray];

time = cumsum(Powercycle(:,2))';
% xaxis=1:1:length(pressure);
% xaxis=xaxis.*timestep;
% xaxis=xaxis./3600;
% time=xaxis;

end

