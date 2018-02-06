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
loadNHData = 0;
loadIVLData = 1;
%%
importResSizeChart;

d = strsplit(mfilename('fullpath'),filesep);
nd = strjoin(d(1:end-2),filesep);

if (loadNHData)
    dataTopLevel = [nd,filesep,'NH_data',filesep];
    
    load([dataTopLevel,'prototypes.mat']);
    
    fields = fieldnames(prototype);
    
end

if (loadIVLData)
    dataTopLevel = [nd,filesep,'IVL_data',filesep];

    load([dataTopLevel,'prototypes.mat']);

    fields = fieldnames(prototype);
end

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
    data = imFeed([dir_path,MF,'.csv']);
    %%
    parsedData = data;
    
    parsedData.timestamp = regexprep(parsedData.timestamp,'[T]',' ' );
    
    parsedData.timestamp = datetime(parsedData.timestamp,'InputFormat','yyyyMMdd HHmmss');
    
    idxToSkip = find(isnat(parsedData.timestamp) == 1);
    
    clear data;
    %%
    % remove bad data
    parsedData.timestamp(idxToSkip) = [];
    
    [d,i] = sort(parsedData.timestamp);
    
    v = parsedData.voltage(i);
    
    parsedData.timestamp = d;
    parsedData.voltage = v;
    
    d = diff(parsedData.voltage);
    labels = find(d == 0);

parsedData.voltage(labels) = 0;

    %%
    powerStats = struct;
    idx = 1;
    for j=1:length(parsedData.timestamp) -1

        %powerStats(i).midpointTime = midpointtime(i);
        %powerStats(i).startTime = StartTime(i);
        %powerStats(i).stopTime = StopTime(i);
        timeFrame = minutes(parsedData.timestamp(j+1) - parsedData.timestamp(j));
        while (timeFrame > powerConstants.dataGapDuration)
            j = j +1;
            timeFrame = minutes(parsedData.timestamp(j+1) - parsedData.timestamp(j));
        end
        powerStats(idx).V_RMS = parsedData.voltage(j);
        powerStats(idx).duration = timeFrame;
        powerStats(idx).startTime = parsedData.timestamp(j);
        powerStats(idx).stopTime = parsedData.timestamp(j+1);

        if (parsedData.voltage(j) <= powerConstants.uvlo)
            powerStats(idx).status = -1;
        elseif (parsedData.voltage(j) >= powerConstants.ovlo)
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
    