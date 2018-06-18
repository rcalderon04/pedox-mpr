%% PATHS
addpath(genpath('../Pedox_data'));

%% 

pc=[0 5; 1 2 ; 0 4; 1 3];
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

d = strsplit(mfilename('fullpath'),filesep);
nd = strjoin(d(1:end-2),filesep);

dataTopLevel = [nd,filesep,'NH_data',filesep];

load([dataTopLevel,'prototypes.mat']);

fields = fieldnames(prototype);


powerConstantsSuffix = '_powerConstants.mat';

%%

for i=1:length(fields)
    MF = fields{i};
    dir_path = [dataTopLevel,MF,filesep];
    powerCon = [dir_path,MF,powerConstantsSuffix];
    if (exist(powerCon,'file'))
        load(powerCon);
    else
        %default
        powerConstants = struct;
        powerConstants.uvlo = 200;%171.6
        powerConstants.ovlo = 253;
        powerConstants.minDuration = 0;%5; %minutes
        powerConstants.dataGapDuration = 5;
    end
    
    %%
    nh = importNH([dir_path,MF,'.csv']);
    
    %%
    powerStats = struct;
    idx = 1;
    for j=1:length(nh.timestamp) -1

        %powerStats(i).midpointTime = midpointtime(i);
        %powerStats(i).startTime = StartTime(i);
        %powerStats(i).stopTime = StopTime(i);
        timeFrame = minutes(nh.timestamp(j+1) - nh.timestamp(j));
        while (timeFrame > powerConstants.dataGapDuration)
            j = j +1;
            timeFrame = minutes(nh.timestamp(j+1) - nh.timestamp(j));
        end
        powerStats(idx).V_RMS = nh.EVLN(j);
        powerStats(idx).duration = timeFrame;
        powerStats(idx).startTime = nh.timestamp(j);
        powerStats(idx).stopTime = nh.timestamp(j+1);

        if (nh.EVLN(j) <= powerConstants.uvlo)
            powerStats(idx).status = -1;
        elseif (nh.EVLN(j) >= powerConstants.ovlo)
            powerStats(idx).status = 1;
        else
            powerStats(idx).status = 0;
        end

        idx = idx + 1;
    end
    %%
    simplePowerTimeseries = struct;
    pc = [~abs([powerStats.status])',([powerStats.duration]./60)'];
    
    
    simplePowerTimeseries.powerCycle = pc;
    simplePowerTimeseries.startTime = [powerStats.startTime];
    simplePowerTimeseries.month = month([powerStats.startTime]);
    
    save([dir_path,MF,'_simplePowerTimeseries'],'simplePowerTimeseries');
end
    