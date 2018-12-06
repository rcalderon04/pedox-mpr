function [ data ] = parseRawData_MAIN( p )
%

%
%   generates '_simplePowerTimeseries' for use with MODEL MPR
%
%   INPUT DATA is from MATLAB thingspeak query, the data is preprocessed
%   for start date and TIME sorting

powerConstants = struct;
powerConstants.uvlo = 200;%171.6
powerConstants.ovlo = 253;
powerConstants.minDuration = 0;%5; %minutes
powerConstants.dataGapDuration = 5;

addpath(genpath('./libraries'));
%%

[filename,dirPath] = uigetfile();

% load([dirPath,'p.mat']);
% PR = p.id;

% dirPath = ['C:\Users\rcalderon\Desktop\PedOx\PedOx\LowPressureReservoir\Data\Envision\OberKamoth\',PR,'\'];
% filename = [PR,'.csv'];

% data = imFeed([dirPath,filename]);
%%
% parsedData = data;
% 
% parsedData.timestamp = regexprep(parsedData.timestamp,'[T]',' ' );
% 
% parsedData.timestamp = datetime(parsedData.timestamp,'InputFormat','yyyyMMdd HHmmss');
% 
% if (isfield(p,'endTime'))
%     rm = find(parsedData.timestamp > p.endTime | parsedData.timestamp < p.startTime);
%     
% else 
%     % remove extra data (prior to start time)
%     rm = find(parsedData.timestamp < p.startTime);
% end
% 
% 
% clear data;

%% remove bad data



% idxToSkip = find(isnat(parsedData.timestamp) == 1);
% idxToSkip = unique([idxToSkip;rm]);
% t = struct2table(parsedData);
% 
% t(idxToSkip,:) = [];
% 
% [d,i] = sort(t.timestamp);
% 
% t = t(i,:);

%%
data = importRawData([dirPath,filename]);

%% show power outages
dd = diff(data.ACVOLTAGERMS);
labels = find(dd == 0);

data.ACVOLTAGERMS(labels) = 0;
data.voltage = data.ACVOLTAGERMS;


% remove repeated data, artifacts
d = diff(data.TIMESTAMPUTC);
c = find(d == 0);
data(c,:) = [];

% find DATA gaps, remove
d = diff(data.TIMESTAMPUTC);
gaps = find(minutes(d) > powerConstants.dataGapDuration);
d(gaps) = 0;

% add DURATION to table
g = table;
d(end+1) = 1;
g.duration = d;
data = [data, g];

%%

%datevector = datetime(data.Timestamps,'format','MMMM-yyyy');



%% Create power series for use with MPR model input
    
    v = table;
    outofrangeVoltageIdx = (data.ACVOLTAGERMS > powerConstants.ovlo | data.ACVOLTAGERMS < powerConstants.uvlo);
    inrangeVoltageIdx = ~outofrangeVoltageIdx;
    
    v.powerGood = inrangeVoltageIdx;
    data = [data,v];
        
    simplePowerTimeseries = struct;
    pc = [[data.powerGood],([hours(data.duration)])];
    simplePowerTimeseries.powerCycle = pc;
    simplePowerTimeseries.TIMESTAMPUTC = data.TIMESTAMPUTC;    
    
    
    %%
    save([dirPath,'PowerTimeSeries'],'data');
    writetable(data,[dirPath,'PowerTimeSeries.csv']);
    save([dirPath,'_simplePowerTimeseries'],'simplePowerTimeseries');
    
%     powerStats = struct;
%     idx = 1;
%     for j=1:length(t.timestamp) -1
% 
%         %powerStats(i).midpointTime = midpointtime(i);
%         %powerStats(i).startTime = StartTime(i);
%         %powerStats(i).stopTime = StopTime(i);
%         timeFrame = minutes(t.timestamp(j+1) - t.timestamp(j));
%         while (timeFrame > powerConstants.dataGapDuration)
%             j = j +1;
%             timeFrame = minutes(t.timestamp(j+1) - t.timestamp(j));
%             
%         end
%         powerStats(idx).V_RMS = t.voltage(j);
%         powerStats(idx).duration = timeFrame;
%         powerStats(idx).startTime = t.timestamp(j);
%         powerStats(idx).stopTime = t.timestamp(j+1);
% 
%         if (t.voltage(j) <= powerConstants.uvlo)
%             powerStats(idx).status = -1;
%         elseif (t.voltage(j) >= powerConstants.ovlo)
%             powerStats(idx).status = 1;
%         else
%             powerStats(idx).status = 0;
%         end
% 
%         idx = idx + 1;
%     end

%     
%     simplePowerTimeseries = struct;
%     pc = [~abs([powerStats.status])',([powerStats.duration]./60)'];
%     
%     
%     simplePowerTimeseries.powerCycle = pc;
%     simplePowerTimeseries.startTime = [powerStats.startTime];
%     simplePowerTimeseries.month = month([powerStats.startTime]);
%     
%     save([dirPath,'_simplePowerTimeseries'],'simplePowerTimeseries');
    
%% RUM MPR MODEL with POWER SERIES

% local model location
addpath('C:\Users\rcalderon\Dropbox (IVL)\pedox-mpr\pedox-mpr\Software\model_dev\pedox_model_integration\src\');


output = runModelMPR(simplePowerTimeseries);

save([dirPath,'modelMPR'],'output','-v7.3');

%% RUN MPR MODEL with POWER SERIES and PATIENT LOAD

RunPatientModel = false;
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
if RunPatientModel
    
pData = importPatientDataset([pwd,filesep,'Merged_dataset.xlsx'],'Consolidated_dataset_clean');
pData = modifyPatientData(pData);

idx = strfind(filename,'_');
facilityIdx = find(contains(pData.facilityfacty,lower(filename(1:idx-1))));


simpleFlowTimeSeries = struct;
simpleFlowTimeSeries.TIMESTAMPUTC = data.TIMESTAMPUTC;    
simpleFlowTimeSeries.flowHigh = zeros(length(simpleFlowTimeSeries.TIMESTAMPUTC),1);
simpleFlowTimeSeries.flowLow = zeros(length(simpleFlowTimeSeries.TIMESTAMPUTC),1);
simpleFlowTimeSeries.uuid = cell(length(simpleFlowTimeSeries.TIMESTAMPUTC),1);
simpleFlowTimeSeries.flowSetting = {'High','Low'};

simpleFlowTimeSeries.patientTreatment = {};

for i=1:length(facilityIdx)
    ts = find(simpleFlowTimeSeries.TIMESTAMPUTC >= pData.enrollDT(facilityIdx(i)) &...
        simpleFlowTimeSeries.TIMESTAMPUTC <= pData.endTreatmentDT(facilityIdx(i)));
    simpleFlowTimeSeries.uuid(ts) = pData.uuid(facilityIdx(i));
    simpleFlowTimeSeries.flowHigh(ts) = pData.oxygenDeliveryHigh(facilityIdx(i));
    simpleFlowTimeSeries.flowLow(ts) = pData.oxygenDeliveryLow(facilityIdx(i));

    simpleFlowTimeSeries.patientTreatment{i,1} = pData.uuid(facilityIdx(i));
    simpleFlowTimeSeries.patientTreatment{i,2} = min(ts);
    simpleFlowTimeSeries.patientTreatment{i,3} = max(ts);
    simpleFlowTimeSeries.patientTreatment{i,4} = pData.oxygenDeliveryHigh(facilityIdx(i));
    simpleFlowTimeSeries.patientTreatment{i,5} = pData.oxygenDeliveryLow(facilityIdx(i));
    if ~isempty(ts)
        simpleFlowTimeSeries.patientTreatment{i,6} = simpleFlowTimeSeries.TIMESTAMPUTC(min(ts));
        simpleFlowTimeSeries.patientTreatment{i,7} = simpleFlowTimeSeries.TIMESTAMPUTC(max(ts));
    else
        simpleFlowTimeSeries.patientTreatment{i,6} = [];
        simpleFlowTimeSeries.patientTreatment{i,7} = [];
    end
    
end

writetable(pData,[dirPath,'modifiedMergedDataset.xlsx']);

mprOutputWithPatientData = runModelMPR_patientLoad(simplePowerTimeseries,simpleFlowTimeSeries);
save([dirPath,'modelMPRwithPatientData'],'mprOutputWithPatientData','-v7.3');

% try to add patient specific care information, 
% how many liters a patient is treated
% - liters from MPR
% - liters delievered to patient (total liters)
% - percent coverage by MPR

for ii=1:size(simpleFlowTimeSeries.patientTreatment,1)
    dx = find(~cellfun(@isempty,mprOutputWithPatientData(1).modelRawTimeSeries.uuid));
    [uuid,l,idx] = unique(mprOutputWithPatientData(1).modelRawTimeSeries.uuid(dx));
    dd = findseq(idx);
    for ij=1:length(dd)
        idxes = dx(dd(ij,2):dd(ij,3));
        
        % power off and oxygen not empty
        mprDeliveryIdx = idxes & ~mprOutputWithPatientData(1).modelRawTimeSeries.powerStatus(idxes) &...
            ~mprOutputWithPatientData(1).modelRawTimeSeries.oxygenOutage(idxes);
        
        % power on
        oxygenDeliveryIdx = idxes & mprOutputWithPatientData(1).modelRawTimeSeries.powerStatus(idxes);
        
        oxygenOutageIdx = idxes & mprOutputWithPatientData(1).modelRawTimeSeries.powerStatus(idxes) &...
            mprOutputWithPatientData(1).modelRawTimeSeries.oxygenOutage(idxes);
        
        powerOutageIdx = idxes & mprOutputWithPatientData(1).modelRawTimeSeries.powerStatus(idxes);
        
        litersDelivered = mprOutputWithPatientData(1).modelRawTimeSeries.flowRate(oxygenDeliveryIdx) .*...
            mprOutputWithPatientData(1).modelRawTimeSeries.timestamp(oxygenDeliveryIdx);
        
        mprLitersDelivered = mprOutputWithPatientData(1).modelRawTimeSeries.flowRate(mprDeliveryIdx) .*...
            mprOutputWithPatientData(1).modelRawTimeSeries.timestamp(mprDeliveryIdx);
        
        timeOxygenOutage = sum(mprOutputWithPatientData(1).modelRawTimeSeries.timestamp(oxygenOutageIdx));
        
        timePowerOutage = sum(mprOutputWithPatientData(1).modelRawTimeSeries.timestamp(powerOutageIdx));
        
        
        
    end
    
end

sC  = cell2table(simpleFlowTimeSeries.patientTreatment);
sC.Properties.VariableNames = {'uuid','treamentStartIdx','treamentStopIdx','flowHigh','flowLow','treatmentStartDT','treatmentStopDT'};

writetable(sC,[dirPath,'patientTreatment.csv']);

try
ii = 1;
for i=1:length(mprOutputWithPatientData)
    T = struct2table(mprOutputWithPatientData(i).modelRawTimeSeries);
    writetable(T,[dirPath,'patientModelRawTimeSeries_',num2str(i),'.csv']);
    
    mprOutputWithPatientData(i).modelinput.id = mprOutputWithPatientData(i).id;
    if (length(mprOutputWithPatientData(i).oxygenOutageIdentifier.uuid) > 1)
        fNames = fieldnames(mprOutputWithPatientData(i).oxygenOutageIdentifier);
        for k=1:length(mprOutputWithPatientData(i).oxygenOutageIdentifier.uuid)
            for j=1:length(fNames)
                tStruct.(fNames{j}) = mprOutputWithPatientData(i).oxygenOutageIdentifier.(fNames{j})(k);
            end
            cStruct(ii) = catstruct(tStruct,...
                mprOutputWithPatientData(i).modelinput);
            ii = ii + 1;
        end
    else
        cStruct(ii) = catstruct(mprOutputWithPatientData(i).oxygenOutageIdentifier,...
            mprOutputWithPatientData(i).modelinput);
        ii = ii + 1;
    end
    
    
    %cStruct(i).id = mprOutputWithPatientData(i).id;
end

catch me
    
end

T = struct2table(cStruct);
writetable(T,[dirPath,'patientOutageIdentifier.csv']);

end

%%

% hh = figure;grid on;hold on;
% plot(output.CDF.performanceTimebin,output.CDF.performanceCDF);
% plot(output.CDF.performanceTimebin,output.CDF.performanceOccurance);
% ylabel('Cumulative Probabilty Density Function');
% xlabel('Oxygen Outage [minutes]');
% legend('TimeWeighted','Occurance');
% saveas(hh,[dirPath,PR,'performanceCDF.png']);

%%
% [ powerOutageMonth, powerStatistics, cdf, powerStats] = generatePowerData(parsedData,powerConstants, p);
% pOutagePerMonth = struct2table(powerOutageMonth);
% 
% h = figure;hold on;grid on;grid minor;plot(cdf.TimeBin,cdf.CDF);plot(cdf.TimeBin,cdf.occuranceCDF);legend({'TimeWeighted','Occurance'},'Location','NorthOutside');
% xlabel('Power Outage [mins]');
% ylabel('Cumulative Probability Density Function');
% saveas(h,[dirPath,PR,'_CPDF_PB.png']);
% saveas(h,[dirPath,PR,'_CPDF_PB.fig']);

[y,m,~] = ymd(data.Timestamps);
ym = [m,y];
unique(ym,'rows');
un = unique(ym,'rows');

for i = 1:size(un,1)
    
    idxes = find(ym == un(i));
    temp = data.Timestamps(idxes);
    str = char(datetime(temp(1),'format','MMMM-yyyy'));
    
    h1 = figure;grid on;
    plot(data.Timestamps(idxes),data.ACVOLTAGERMS(idxes));
    ylabel('Voltage (AC RMS)');
    locationStr = filename(1:strfind(filename,'_raw')-1);
    saveas(h1,[dirPath,locationStr,'_',str,'_timeseries.png']);

    stats = generatePowerData(data(idxes,:));
    save([dirPath,'powerStats_',str],'stats');

    tt = struct2table(stats.power);
    writetable(tt,[dirPath,'_',str,'_powerOutageStats.csv']);
    
end

str = 'all';

h1 = figure;grid on;
plot(data.Timestamps,data.ACVOLTAGERMS);
ylabel('Voltage (AC RMS)');
locationStr = filename(1:strfind(filename,'_raw')-1);
saveas(h1,[dirPath,locationStr,'_',str,'_timeseries.png']);

stats = generatePowerData(data);
save([dirPath,'powerStats_',str],'stats');

tt = struct2table(stats.power);
writetable(tt,[dirPath,'_',str,'_powerOutageStats.csv']);


h2 = figure;grid on;hold on;
plot(stats.CDF.timebin,stats.CDF.CDF);
plot(stats.CDF.timebin,stats.CDF.occurance);
ylabel('Cumulative Probabilty Density Function');
xlabel('Power Outage [minutes]');
legend('TimeWeighted','Occurance');
saveas(h2,[dirPath,filename,'powerCDF.png']);

mprM = [dirPath,'mprModel'];
mkdir(mprM);
plotModelData( output,stats, mprM);

if RunPatientModel
mprM = [dirPath,'mprModelwithPatientData'];
mkdir(mprM);
plotModelDataWithPatientData( mprOutputWithPatientData,stats, mprM);
end


% save([dirPath,PR,'_CDF_Data'],'cdf');
% save([dirPath,PR,'powerStatistics'],'powerStatistics');
% save([dirPath,PR,'_powerConstants'],'powerConstants');
% writetable(pOutagePerMonth,[dirPath,PR,'_powerOutageMonth.csv']);

end

