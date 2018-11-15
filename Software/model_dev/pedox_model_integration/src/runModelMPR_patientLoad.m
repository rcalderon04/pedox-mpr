

function [output] = runModelMPR_patientLoad(simplePowerTimeseries, simpleFlowTimeSeries)


%% CONSTANTS
RES_SIZE_GALLON_30 = .113562;       %   m^3
RES_SIZE_GALLON_60 = .227125;
RES_SIZE_GALLON_80 = .302833;

%AIRSEP_MAX_PRESSURE_GENERATED = 52; % PSIA

MPR_MAX = 150 + 14.7;               % PSIA
MPR_ALT_0 = 120 + 14.7;             % PSIA
MPR_ALT_1 = 100 + 14.17;            % PSIA
MPR_ALT_2 = 72.5 + 14.17;           % PSIA


REGULATOR_BACKPRESSURE = 34.7;      % PSIA

AIRSEP_WATTAGE = .500;               % 10LPM AIRSEP KW

flowArray = [simpleFlowTimeSeries.flowHigh,simpleFlowTimeSeries.flowLow];
% LPR G60, LPR G80, MPR G30, MPR G60, MPR G80, UF ME36
resSizeArray = [RES_SIZE_GALLON_30,RES_SIZE_GALLON_30,RES_SIZE_GALLON_30,RES_SIZE_GALLON_30];
resPressureArray = [MPR_MAX,MPR_ALT_0,MPR_ALT_1,MPR_ALT_2];
resString = {'MPR AS10 G30','MPR AS10 G30','MPR AS10 G30','MPR AS10 G30'};

TEMPERATURE_STP_K = 295;

    p = 0;
    try
        %load(timeSeriesFile);
        idx = find(~[simplePowerTimeseries.powerCycle(:,1)]);
        tNoPower = sum([simplePowerTimeseries.powerCycle(idx,2)]) * 60;
        
        %modelData = struct;
        output = struct;
        
        ii = 1;
        h1 = figure;hold on;grid on;grid minor;
        %% iterate over RESERVOIR size and FLOW RATE
        for k=1:size(flowArray,2)
            for j=1:length(resSizeArray)
                
                [t, p, timedead, timeoff, timeon, OutageZero, TotalOutage,flowArrayDrain,timeDrain,timeFilling,stateArray]=FillDrainFunction_v5(...
                    'Volume', resSizeArray(j),...
                    'Flow', flowArray(:,k),...
                    'PHighInput',resPressureArray(j),...
                    'Temperature',TEMPERATURE_STP_K,...
                    'BackPressurePSIA',REGULATOR_BACKPRESSURE,...
                    'Powercycle',simplePowerTimeseries.powerCycle,...
                    'concentratorFlowRate',10);
                
                % pascals to PSIA
                p=p./101325.*14.68;
                
                %
                powerArray = stateArray(1,:);
                fillArray = stateArray(2,:);
                drainArray = stateArray(3,:);
                oxyOutageArray = stateArray(4,:);
                
                output(ii).modelRawTimeSeries.timestamp = simplePowerTimeseries.TIMESTAMPUTC;
                output(ii).modelRawTimeSeries.flowRate = flowArray(:,k);
                output(ii).modelRawTimeSeries.powerStatus = powerArray';
                output(ii).modelRawTimeSeries.oxygenOutage = oxyOutageArray';
                output(ii).modelRawTimeSeries.uuid = simpleFlowTimeSeries.uuid;
                output(ii).modelRawTimeSeries.pressure = p';
                
                % hours to minutes
                t = t.*60;
                figure;plot(t,p);
                
                % FIND reservoir EMPTY conditions
                cutoffIdx = find(p < REGULATOR_BACKPRESSURE & ~[powerArray]);
                
                % 1s = reservoir empty condition
                iidx = find(oxyOutageArray);
                
                if ~isempty(oxyOutageArray)
                    oxyOutage = [];
                    idxSeg = [];
                    
                    % returns all segments from oxygen outage array
                    oxyOutageMatrix = findseq(oxyOutageArray);
                    
                    % filter, get only oxygen outages
                    fIdx = find(oxyOutageMatrix(:,1));
                    oxyOutageMatrix = oxyOutageMatrix(fIdx,:);
                    
                    for kk=1:size(oxyOutageMatrix,1)
                        idxSeg = [idxSeg,oxyOutageMatrix(kk,2):oxyOutageMatrix(kk,3)];
                    end
                    
                    % compare all outages with 2+ length segments
                    c = ismember(iidx,idxSeg);
                    % combine to single array
                    isolatedEvents = iidx(find(~c));

                    smallOutage = [];
                    for i=1:length(isolatedEvents)
                        % reformat to match findseq output
                        smallOutage(i,:) = [0,isolatedEvents(i),isolatedEvents(i),1];
                    end
                    oxyOutageMatrix = [oxyOutageMatrix;smallOutage];
                    [~,nIdx] = sort(oxyOutageMatrix(:,2));
                    oxyOutageMatrix = oxyOutageMatrix(nIdx,:);
                    
                    oxygenOutage = [];
                    %% FIND PATIENT SPECIFIC OXYGEN OUTAGES
                        % NOTE: we only care about OXYGEN outages when
                        % patients are connected. We have more power data
                        % than patient data so the model includes oxygen
                        % outages that are because of power outages, we
                        % need to remove them
                    toRemove = [];
                    oxygenOutageIdentifier = {};
                    jk = 1;
                    for kk=1:size(oxyOutageMatrix,1)
                        idx = find(oxyOutageArray(oxyOutageMatrix(kk,2):oxyOutageMatrix(kk,3))' & ...
                            ~cellfun(@isempty,simpleFlowTimeSeries.uuid(oxyOutageMatrix(kk,2):oxyOutageMatrix(kk,3))));
                        if isempty(idx)
                            toRemove = [toRemove,kk];
                        else
                            oxygenOutageIdentifier.uuid(jk) = unique(simpleFlowTimeSeries.uuid(oxyOutageMatrix(kk,2):oxyOutageMatrix(kk,3)));
                            oxygenOutageIdentifier.outageLength(jk) = num2cell(length(idx));
                            oxygenOutageIdentifier.outageStart(jk) = simpleFlowTimeSeries.TIMESTAMPUTC(idx(1));
                            oxygenOutageIdentifier.outageStop(jk) = simpleFlowTimeSeries.TIMESTAMPUTC(idx(end));
                            jk = jk + 1;
                        end
                        %                             idx = find(oxyOutageArray' & ...
                        %                                 ~cellfun(@isempty,simpleFlowTimeSeries.uuid));

                        % oxygenOutage = minutes
                        %oxygenOutage(kk) = oxyOutageMatrix(kk,4);
                        %oxygenOutage(kk) = oxyOutageMatrix(kk,4)*4/60;
                    end
                    
                    oxyOutageMatrix(toRemove,:) = [];
                    
                 
                    totalMinutes_oxygenoutage = sum(oxyOutageMatrix(:,4));
                    if (totalMinutes_oxygenoutage > 0)
                        oxygenOutage = oxyOutageMatrix(:,4)';

                        %% CDF for OXYGEN OUTAGE
                        inc = 100000;
                        %l = 0.1:inc:max(pb);
                        %l = linspace(0.1,max(oxygenOutage),inc);
                        TimeBin_p = linspace(0.1,max(oxygenOutage),inc);
                        h = histogram(oxygenOutage,inc);
                        %                             TimeBin = linspace(0.1,max(pb),length(l));
                        %                             h = histogram(pb,length(l));

                        counts = h.Values;
                        bin_width = diff(TimeBin_p);
                        tt = [TimeBin_p,TimeBin_p(end)+5];
                        c = histogram(oxygenOutage,tt,'normalization','cdf');
                        performanceOutageOccuranceCDF = c.Values;


                        %performance_PDF = counts .* TimeBin_p ./ totalMinutes_oxygenoutage;
                        performance_PDF = c.BinCounts .* TimeBin_p ./ totalMinutes_oxygenoutage;
                        performance_CDF = cumsum(performance_PDF);
                        runningOutage = cumsum(c.BinCounts .* TimeBin_p);
                        
                        %runningOutage_p = cumsum(counts .* TimeBin);
                        close all;
                        pb1 = oxygenOutage>0;

                        performance_std = std(oxygenOutage(pb1));
                        performance_mean = mean(oxygenOutage(pb1));
                        performance_median = median(oxygenOutage(pb1));
                        
                        
                        
                    else
                        oxygenOutage = 0;
                        totalMinutes_oxygenoutage = 0;
                        performance_PDF = 0;
                        performance_CDF = 0;
                        performanceOutageOccuranceCDF = 0;
                        runningOutage = 0;
                        TimeBin_p = 0;
                        %runningOutage_p = 0;
                        performance_median = 0;
                        performance_mean = 0;
                        performance_std = 0;
                    end
                    
                    
%                     pb = [];
%                     [b, n, idx] = RunLength_M(cutoffIdx - (1:length(cutoffIdx)));
%                     
%                     for kk=1:length(idx)
%                         %pb(kk) = sum(t(cutoffIdx(idx(kk):idx(kk)+n(kk)-1)));
%                         %pb(kk) = abs(diff(t(cutoffIdx(idx(kk))),t(cutoffIdx(idx(kk)+n(kk)-1))));
%                         pb(kk) = abs(t(cutoffIdx(idx(kk)+n(kk)-1)) - t(cutoffIdx(idx(kk))));
%                     end
%                     %pb = pb.*60;
%                     totalMinutes_pb = sum(pb);
%                     
%                     inc = 400;
%                     %l = 0.1:inc:max(pb);
%                     l = linspace(0.1,max(pb),inc);
%                     TimeBin = linspace(0.1,max(pb),inc);
%                     h = histogram(pb,inc);
%                     %                             TimeBin = linspace(0.1,max(pb),length(l));
%                     %                             h = histogram(pb,length(l));
%                     
%                     counts = h.Values;
%                     bin_width = diff(TimeBin);
%                     tt = [TimeBin,TimeBin(end)+5];
%                     c = histogram(pb,tt,'normalization','cdf');
%                     occuranceCDF = c.Values;
%                     close all;
%                     
%                     PDF = counts .* TimeBin ./ totalMinutes_pb;
%                     CDF = cumsum(PDF);
%                     
%                     %plot( h1.CurrentAxes,TimeBin,CDF);
%                     %plot( h1.CurrentAxes,TimeBin,occuranceCDF);
%                     %legend(h1.CurrentAxes,{['TimeWeighted : ',num2str(m)],['Occurance : ',num2str(m)]},'Location','NorthOutside');
%                     
%                     
%                 else
%                     pb = 0;
%                     totalMinutes_pb = 1;
%                     PDF = 0;
%                     CDF = 0;
%                     occuranceCDF = 0;
%                 end
%                 
%                 fillIDX = find(fillArray);
%                 if ~isempty(fillIDX)
%                     tFill = [];
%                     [q,w,e] = RunLength_M(fillIDX - (1:length(fillIDX)));
%                     
%                     for kk=1:length(e)
%                         tFill(kk) = abs(t(fillIDX(e(kk)+w(kk)-1)) - t(fillIDX(e(kk))));
%                         
%                     end
%                     %tFill = tFill;
%                     totalMinutesFill = sum(tFill);
%                     
%                 end
                end
                
                flowIDX = (fillArray | drainArray);
                %tNoPower = sum(~powerArray)  / 60;
                tPower = sum(powerArray);
                
                tFill = sum(simplePowerTimeseries.powerCycle(logical(fillArray),2)) * 60;
                
                output(ii).CDF.performanceCDF = performance_CDF;
                output(ii).CDF.performancePDF = performance_PDF;
                output(ii).CDF.performanceOccurance = performanceOutageOccuranceCDF;
                output(ii).CDF.performanceTimebin = TimeBin_p;
                output(ii).CDF.performanceOutageSum = runningOutage;
                
                output(ii).oxygenOutageSeg = oxyOutageMatrix;
                output(ii).oxygenOutageIdentifier = oxygenOutageIdentifier;
                
                output(ii).oxygen.outage_std = performance_std;
                output(ii).oxygen.outage_mean = performance_mean;
                output(ii).oxygen.outage_median = performance_median;
                output(ii).oxygen.tNoOxygen = totalMinutes_oxygenoutage;
                
                output(ii).oxygen.oxygenOutageCount = size(oxyOutageMatrix,1);
                output(ii).oxygen.tPower = tPower;
                output(ii).oxygen.tNoPower = tNoPower;
                output(ii).oxygen.tTotal = t(end);
                output(ii).oxygen.tFill = tFill;
                output(ii).oxygen.tFillPerWeek = tFill / (t(end) / 10080);
                output(ii).oxygen.resCoveragePercent = (tNoPower - totalMinutes_oxygenoutage) / tNoPower;
                output(ii).oxygen.percentOxygenOutageTime = 1 - output(ii).oxygen.resCoveragePercent;
                
                
                idxx = find(simpleFlowTimeSeries.flowHigh & simplePowerTimeseries.powerCycle(:,1));
                overlapD = simplePowerTimeseries.powerCycle(idxx,2);
                
                output(ii).oxygen.tPatientLoadAndPowerOutage = sum(overlapD) * 60;
                output(ii).oxygen.mprPerformanceAgainstConcentrator = ...
                    (output(ii).oxygen.tPatientLoadAndPowerOutage - output(ii).oxygen.tNoOxygen)...
                        / output(ii).oxygen.tPatientLoadAndPowerOutage;
                output(ii).oxygen.mprLitersDelivered = 
                
                %output.modeloutput = struct;
                output(ii).modeloutput.percentTimeEmptyDuringOutage = timedead;
                output(ii).modeloutput.powerOffTime = timeoff / 60;
                output(ii).modeloutput.powerTimeOn = timeon / 60;
                
                output(ii).modeloutput.modeltimeseries_raw = [t;p];
                %output(ii).modeloutput.modeltimeseries.date = simplePowerTimeseries.timestamp(1);
                output(ii).modeloutput.modeltimeseries.pressure = p;
                
                %output.modelinput = struct;
                
                output(ii).modelinput.reservoirSize = resSizeArray(j);
                output(ii).modelinput.reservoirPressure = resPressureArray(j);
                output(ii).modelinput.minimumBackpressure = REGULATOR_BACKPRESSURE;
                output(ii).modelinput.resString = resString{j};
                output(ii).modelinput.flowSetting = simpleFlowTimeSeries.flowSetting(k);
                
                output(ii).id = ii;
                
                output(ii).modelRawTimeSeries.reservoirSize = repmat(resSizeArray(j),length(simpleFlowTimeSeries.uuid),1);
                output(ii).modelRawTimeSeries.reservoirPressure = repmat(resPressureArray(j),length(simpleFlowTimeSeries.uuid),1);
                output(ii).modelRawTimeSeries.flowSetting = repmat(simpleFlowTimeSeries.flowSetting(k),length(simpleFlowTimeSeries.uuid),1);
                output(ii).modelRawTimeSeries.id = repmat(ii,length(simpleFlowTimeSeries.uuid),1);
                
                
                ii = ii + 1;
                
                %%
                
%                 iidx = find(~[powerArray]);
%                 powerOutageCount = length(iidx);
%                 tNoPower = powerOutageCount * (4/60);
%         
%                 totalMinutes = t(end);
%                 
%                 aa = cumsum(flowArray(k) * drainArray) * (4/60);
%                 
%                 g = find(~[powerArray] & p >= REGULATOR_BACKPRESSURE);
%                 kk = length(g) * flowArray(k) * (4/60);
%                 averageFlowDuringOutage = sum(kk) / (length(g)* (4/60));
%                 
%                 
%                 flowIDX = (fillArray | drainArray);
%                 
%                 cdf = struct;
%                 cdf.PDF = PDF;
%                 cdf.CDF = CDF;
%                 cdf.occuranceCDF = occuranceCDF;
%                 cdf.TimeBin = TimeBin;
%                 
%                 
%                 %modelData(ii).date = datetime(simplePowerTimeseries.startTime(mIdx(1)),'Format','MMMM-yyyy');
%                 %modelData(ii).powerCycle = simplePowerTimeseries.powerCycle(mIdx,:);
%                 %modelData(ii).modeltimeseries = [t;p];
%                 modelData(ii).resCoverage = struct;
%                 
%                 modelData(ii).resCoverage.totalMinutesRecorded = totalMinutes;
%                 
%                 modelData(ii).resCoverage.noOxygenSegments = pb;
%                 modelData(ii).resCoverage.tNoFlow = sum(pb);
%                 modelData(ii).resCoverage.resCoveragePercent = (tNoPower - modelData(ii).resCoverage.tNoFlow) / tNoPower;
%                 modelData(ii).resCoverage.tNoPower = tNoPower;
%                 modelData(ii).resCoverage.averageFlowDuringOutage = averageFlowDuringOutage;
%                 
%                 modelData(ii).resCoverage.cumulativeLitersDelivered = length(flowIDX) * flowArray(k) * (4/60);
%                 modelData(ii).resCoverage.cumulativeLitersDeliveredPowerOutage = aa(end);
%         
%                 modelData(ii).resCoverage.cumulativeLitersDeliveredPowerOutageSeries = aa;
%                 %lprData(ii).resCoverage.cumulativeLitersDeliveredPowerOutageDate = [lprTimeSeries(id).startTime];
%                 modelData(ii).resCoverage.cumulativeLitersDeliveredPowerOutageDuration = iidx * flowArray(k) * (4/60);
%                 modelData(ii).resCoverage.concentratorTimeOn = timeon /60;
%                 modelData(ii).resCoverage.concentratorPowerUsageKWH = AIRSEP_WATTAGE * (modelData(ii).resCoverage.concentratorTimeOn/60);
% 
%                 modelData(ii).resCoverage.tankFillSegments = tFill;
%                 modelData(ii).resCoverage.totalMinutesFill = totalMinutesFill;
%                 modelData(ii).resCoverage.concentratorPowerUsageFillKWH = AIRSEP_WATTAGE * (totalMinutesFill/60);
%                 
%                 modelData(ii).resCoverage.avgFillHoursPerWeek = (totalMinutesFill/60) / ((totalMinutes/60) / (7*24));
%                 
%                 modelData(ii).cdf = cdf;
%                 
%                 modelData(ii).modeloutput = struct;
%                 modelData(ii).modeloutput.percentTimeEmptyDuringOutage = timedead;
%                 modelData(ii).modeloutput.powerOffTime = timeoff / 60;
%                 modelData(ii).modeloutput.powerTimeOn = timeon / 60;
%                 modelData(ii).modeloutput.reservoirEmptyCount = OutageZero;
%                 modelData(ii).modeloutput.powerOutageCount = TotalOutage;
%                 modelData(ii).modeloutput.modeltimeseries_raw = [t;p];
%                 modelData(ii).modeloutput.modeltimeseries.date = simplePowerTimeseries.startTime(1);
%                 modelData(ii).modeloutput.modeltimeseries.pressure = p;
%                 
%                 modelData(ii).modelinput = struct;
%                 modelData(ii).modelinput.reservoirSize = resSizeArray(j);
%                 modelData(ii).modelinput.flowRate = flowArray(k);
%                 modelData(ii).modelinput.reservoirPressure = resPressureArray(j);
%                 modelData(ii).modelinput.minimumBackpressure = REGULATOR_BACKPRESSURE;
%                 modelData(ii).modelinput.resString = resString{j};
%                 modelData(ii).modelinput.powerTimeseries = simplePowerTimeseries;
%                 %modelData(ii).prototype = ;
%                 ii = ii + 1;
            end
        end
    catch ME
        disp(ME.identifier);
        disp(ME.stack);
    end
    
    %% save per prototype
    %save([dirPath,'modelMPR'],'output','-v7.3');
end