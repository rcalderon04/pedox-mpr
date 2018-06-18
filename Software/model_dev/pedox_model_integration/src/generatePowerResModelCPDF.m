%% PATHS
addpath(genpath('../Pedox_data'));


%% CONSTANTS
RES_SIZE_GALLON_30 = .113562;       %   m^3
RES_SIZE_GALLON_60 = .227125;
RES_SIZE_GALLON_80 = .302833;
RES_SIZE_GALLON_ME36 = 0.004874;

AIRSEP_MAX_PRESSURE_GENERATED = 52; % PSIA

LPR_MAX = 30 + 14.7;                % PSIA
MPR_MAX = 150 + 14.7;               % PSIA
ULTRAFILL_MAX = 3000 + 14.7;        % PSIA
LPR_FIELD_MAX = 22 + 14.7;          % PSIA

REGULATOR_BACKPRESSURE = 16.7;      % PSIA



AIRSEP_WATTAGE = .500;               % 10LPM AIRSEP KW


flowArray = [0.5,1,5,2,2.374];
% LPR G60, LPR G80, MPR G30, MPR G60, MPR G80, UF ME36
resSizeArray = [RES_SIZE_GALLON_60,RES_SIZE_GALLON_80, RES_SIZE_GALLON_30,RES_SIZE_GALLON_60,RES_SIZE_GALLON_80,RES_SIZE_GALLON_ME36,RES_SIZE_GALLON_80];
resPressureArray = [LPR_MAX,LPR_MAX,MPR_MAX,MPR_MAX,MPR_MAX,ULTRAFILL_MAX,LPR_FIELD_MAX];
resString = {'LPR M10 G60','LPR M10 G80','MPR M10 G30','MPR M10 G60','MPR M10 G80','ELITE AGM','LPR AS10 G80'};

TEMPERATURE_STP_K = 295;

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

timeSeriesSuffix = '_simplePowerTimeSeries.mat';

%%
for i=1:length(fields)
    MF = fields{i};
    dir_path = [dataTopLevel,MF,filesep];
    powerCon = [dir_path,MF,powerConstantsSuffix];
    timeSeries = [dir_path, MF, timeSeriesSuffix];
    p = 0;
    try
        load(timeSeries);
        idx = find(~[simplePowerTimeseries.powerCycle(:,1)]);
        tNoPower = sum([simplePowerTimeseries.powerCycle(idx,2)]) * 60;
        
        modelData = struct;
        ii = 1;
        h1 = figure;hold on;grid on;grid minor;
        %% iterate over RESERVOIR size and FLOW RATE
        for k=1:length(flowArray)
            for j=1:length(resSizeArray)
                
                [t, p, timedead, timeoff, timeon, OutageZero, TotalOutage,flowArrayDrain,timeDrain,timeFilling,stateArray]=FillDrainFunction_v3(...
                    'Volume', resSizeArray(j),...
                    'Flow', flowArray(k),...
                    'PHighInput',resPressureArray(j),...
                    'Temperature',TEMPERATURE_STP_K,...
                    'BackPressurePSIA',REGULATOR_BACKPRESSURE,...
                    'Powercycle',simplePowerTimeseries.powerCycle);
                
                % pascals to PSIA
                p=p./101325.*14.68;
                
                %
                powerArray = stateArray(1,:);
                fillArray = stateArray(2,:);
                drainArray = stateArray(3,:);
                
                % hours to minutes
                t = t.*60;
                figure;plot(t,p);
                
                cutoffIdx = find(p < REGULATOR_BACKPRESSURE & ~[powerArray]);
                if ~isempty(cutoffIdx)
                    pb = [];
                    [b, n, idx] = RunLength_M(cutoffIdx - (1:length(cutoffIdx)));
                    
                    for kk=1:length(idx)
                        %pb(kk) = sum(t(cutoffIdx(idx(kk):idx(kk)+n(kk)-1)));
                        %pb(kk) = abs(diff(t(cutoffIdx(idx(kk))),t(cutoffIdx(idx(kk)+n(kk)-1))));
                        pb(kk) = abs(t(cutoffIdx(idx(kk)+n(kk)-1)) - t(cutoffIdx(idx(kk))));
                    end
                    %pb = pb.*60;
                    totalMinutes_pb = sum(pb);
                    
                    inc = 400;
                    %l = 0.1:inc:max(pb);
                    l = linspace(0.1,max(pb),inc);
                    TimeBin = linspace(0.1,max(pb),inc);
                    h = histogram(pb,inc);
                    %                             TimeBin = linspace(0.1,max(pb),length(l));
                    %                             h = histogram(pb,length(l));
                    
                    counts = h.Values;
                    bin_width = diff(TimeBin);
                    tt = [TimeBin,TimeBin(end)+5];
                    c = histogram(pb,tt,'normalization','cdf');
                    occuranceCDF = c.Values;
                    close all;
                    
                    PDF = counts .* TimeBin ./ totalMinutes_pb;
                    CDF = cumsum(PDF);
                    
                    %plot( h1.CurrentAxes,TimeBin,CDF);
                    %plot( h1.CurrentAxes,TimeBin,occuranceCDF);
                    %legend(h1.CurrentAxes,{['TimeWeighted : ',num2str(m)],['Occurance : ',num2str(m)]},'Location','NorthOutside');
                    
                    
                else
                    pb = 0;
                    totalMinutes_pb = 1;
                    PDF = 0;
                    CDF = 0;
                    occuranceCDF = 0;
                end
                
                fillIDX = find(fillArray);
                if ~isempty(fillIDX)
                    tFill = [];
                    [q,w,e] = RunLength_M(fillIDX - (1:length(fillIDX)));
                    
                    for kk=1:length(e)
                        tFill(kk) = abs(t(fillIDX(e(kk)+w(kk)-1)) - t(fillIDX(e(kk))));
                        
                    end
                    %tFill = tFill;
                    totalMinutesFill = sum(tFill);
                    
                end
                
                
                
                %%
                
                iidx = find(~[powerArray]);
                powerOutageCount = length(iidx);
                tNoPower = powerOutageCount * (4/60);
        
                totalMinutes = t(end);
                
                aa = cumsum(flowArray(k) * drainArray) * (4/60);
                
                g = find(~[powerArray] & p >= REGULATOR_BACKPRESSURE);
                kk = length(g) * flowArray(k) * (4/60);
                averageFlowDuringOutage = sum(kk) / (length(g)* (4/60));
                
                
                flowIDX = (fillArray | drainArray);
                
                cdf = struct;
                cdf.PDF = PDF;
                cdf.CDF = CDF;
                cdf.occuranceCDF = occuranceCDF;
                cdf.TimeBin = TimeBin;
                
                
                %modelData(ii).date = datetime(simplePowerTimeseries.startTime(mIdx(1)),'Format','MMMM-yyyy');
                %modelData(ii).powerCycle = simplePowerTimeseries.powerCycle(mIdx,:);
                %modelData(ii).modeltimeseries = [t;p];
                modelData(ii).resCoverage = struct;
                
                modelData(ii).resCoverage.totalMinutesRecorded = totalMinutes;
                
                modelData(ii).resCoverage.noOxygenSegments = pb;
                modelData(ii).resCoverage.tNoFlow = sum(pb);
                modelData(ii).resCoverage.resCoveragePercent = (tNoPower - modelData(ii).resCoverage.tNoFlow) / tNoPower;
                modelData(ii).resCoverage.tNoPower = tNoPower;
                modelData(ii).resCoverage.averageFlowDuringOutage = averageFlowDuringOutage;
                
                modelData(ii).resCoverage.cumulativeLitersDelivered = length(flowIDX) * flowArray(k) * (4/60);
                modelData(ii).resCoverage.cumulativeLitersDeliveredPowerOutage = aa(end);
        
                modelData(ii).resCoverage.cumulativeLitersDeliveredPowerOutageSeries = aa;
                %lprData(ii).resCoverage.cumulativeLitersDeliveredPowerOutageDate = [lprTimeSeries(id).startTime];
                modelData(ii).resCoverage.cumulativeLitersDeliveredPowerOutageDuration = iidx * flowArray(k) * (4/60);
                modelData(ii).resCoverage.concentratorTimeOn = timeon /60;
                modelData(ii).resCoverage.concentratorPowerUsageKWH = AIRSEP_WATTAGE * (modelData(ii).resCoverage.concentratorTimeOn/60);

                modelData(ii).resCoverage.tankFillSegments = tFill;
                modelData(ii).resCoverage.totalMinutesFill = totalMinutesFill;
                modelData(ii).resCoverage.concentratorPowerUsageFillKWH = AIRSEP_WATTAGE * (totalMinutesFill/60);
                
                modelData(ii).resCoverage.avgFillHoursPerWeek = (totalMinutesFill/60) / ((totalMinutes/60) / (7*24));
                
                modelData(ii).cdf = cdf;
                
                modelData(ii).modeloutput = struct;
                modelData(ii).modeloutput.percentTimeEmptyDuringOutage = timedead;
                modelData(ii).modeloutput.powerOffTime = timeoff / 60;
                modelData(ii).modeloutput.powerTimeOn = timeon / 60;
                modelData(ii).modeloutput.reservoirEmptyCount = OutageZero;
                modelData(ii).modeloutput.powerOutageCount = TotalOutage;
                modelData(ii).modeloutput.modeltimeseries_raw = [t;p];
                modelData(ii).modeloutput.modeltimeseries.date = prototype.(MF).startDate + minutes(t);
                modelData(ii).modeloutput.modeltimeseries.pressure = p;
                
                modelData(ii).modelinput = struct;
                modelData(ii).modelinput.reservoirSize = resSizeArray(j);
                modelData(ii).modelinput.flowRate = flowArray(k);
                modelData(ii).modelinput.reservoirPressure = resPressureArray(j);
                modelData(ii).modelinput.minimumBackpressure = REGULATOR_BACKPRESSURE;
                modelData(ii).modelinput.resString = resString{j};
                modelData(ii).modelinput.powerTimeseries = simplePowerTimeseries;
                modelData(ii).prototype = prototype.(MF);
                ii = ii + 1;
            end
        end
    catch ME
        disp(ME.identifier);
        
    end
    
    %% save per prototype
    save([dir_path, MF,'_modelData'],'modelData','-v7.3');
end
