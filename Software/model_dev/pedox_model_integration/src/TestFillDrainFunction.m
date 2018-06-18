clear all
close all
clc

%% PATHS
addpath(genpath('../Pedox_data'));

%% 

%% CONSTANTS
RES_SIZE_GALLON_30 = .113562;       %   m^3
RES_SIZE_GALLON_60 = .227125;
RES_SIZE_GALLON_80 = .302833;

AIRSEP_MAX_PRESSURE_GENERATED = 52; % PSIA

LPR_MAX = 30 + 14.7;                % PSIA
MPR_MAX = 150 + 14.7;               % PSIA
ULTRAFILL_MAX = 3000 + 14.7;        % PSIA

REGULATOR_BACKPRESSURE = 16.7;      % PSIA

%%
importResSizeChart;

  %%
  pc=[ 1 0.5; 0 1; 1 0.25; 0 3];
  
[t p timedead, timeoff, timeon, OutageZero, TotalOutage]=FillDrainFunction(RES_SIZE_GALLON_30,...
    5,LPR_MAX,...
    295,...
    REGULATOR_BACKPRESSURE,...
    pc);

%%

% pc2=[ 1 0.5; 0 1; 1 0.25; 0 3]
% pc3=[1 4; 0 0.5; 1 3; 0 0.25]
[t p timedead, timeoff, timeon, OutageZero, TotalOutage]=FillDrainFunction(0.227, 5,87, 295, 18.7, pc)
% [t2 p2 timedead, timeoff, timeon, OutageZero, TotalOutage]=FillDrainFunction(0.301, 5, 40, 250, 18.3, pc)
% [t3 p3 timedead, timeoff, timeon, OutageZero, TotalOutage]=FillDrainFunction(0.301, 5, 40, 260, 18.3, pc)
% [t4 p4 timedead, timeoff, timeon, OutageZero, TotalOutage]=FillDrainFunction(0.301, 5, 40, 270, 18.3, pc)
% [t5 p5 timedead, timeoff, timeon, OutageZero, TotalOutage]=FillDrainFunction(0.301, 5, 40, 280, 18.3, pc)
% [t6 p6 timedead, timeoff, timeon, OutageZero, TotalOutage]=FillDrainFunction(0.301, 5, 40, 290, 18.3, pc)
% [t7 p7 timedead, timeoff, timeon, OutageZero, TotalOutage]=FillDrainFunction(0.301, 5, 40, 310, 18.3, pc)

% [t2 p2 tdp2]=FillDrainFunction(0.301, 5, 80, 301, 18.3, pc)


% [t3 p3 tdp3]=FillDrainFunction(0.058, 6, 41.81, 301, 18.3, pc3)

p=p./101325.*14.68;
% p2=p2.*0.000145037738;
% p3=p3.*0.000145037738;
% p4=p4.*0.000145037738;
% p5=p5.*0.000145037738;
% p6=p6.*0.000145037738;
% p7=p7.*0.000145037738;
% p2=p2./101325.*14.68;
plot(t,p,'LineWidth',2)
xlabel('Time (hrs)','FontSize',16)
ylabel('Pressure (psia)','FontSize',16)
grid on
% hold on
% plot(t2, p2,'LineWidth',2)
% plot(t3, p3,'LineWidth',2)
% plot(t4, p4,'LineWidth',2)
% plot(t5, p5,'LineWidth',2)
% plot(t6, p6,'LineWidth',2)
% plot(t7, p7,'LineWidth',2)