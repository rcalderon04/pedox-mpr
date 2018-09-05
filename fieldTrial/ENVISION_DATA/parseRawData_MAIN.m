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

h1 = figure;grid on;
plot(data.TIMESTAMPUTC,data.ACVOLTAGERMS);
ylabel('Voltage (AC RMS)');
saveas(h1,[dirPath,filename,'_timeseries.png']);

stats = generatePowerData(data);
save([dirPath,'powerStats'],'stats');

tt = struct2table(stats.power);
writetable(tt,[dirPath,'powerOutageStats.csv']);


h2 = figure;grid on;hold on;
plot(stats.CDF.timebin,stats.CDF.CDF);
plot(stats.CDF.timebin,stats.CDF.occurance);
ylabel('Cumulative Probabilty Density Function');
xlabel('Power Outage [minutes]');
legend('TimeWeighted','Occurance');
saveas(h2,[dirPath,filename,'powerCDF.png']);


plotModelData( output,stats, dirPath );


% save([dirPath,PR,'_CDF_Data'],'cdf');
% save([dirPath,PR,'powerStatistics'],'powerStatistics');
% save([dirPath,PR,'_powerConstants'],'powerConstants');
% writetable(pOutagePerMonth,[dirPath,PR,'_powerOutageMonth.csv']);

end

