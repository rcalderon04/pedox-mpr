gridPowerCost = 0.19; % $/kWh
concentratorPowerConsumption = .5; %kW
tankOxygenCostPerLiter = 4.8 / 1000; % $ / L

%% CONSTANTS
RES_SIZE_GALLON_30 = .113562;       %   m^3
RES_SIZE_GALLON_60 = .227125;
RES_SIZE_GALLON_80 = .302833;
RES_SIZE_GALLON_ME36 = 0.004874;
LPR_MAX = 30 + 14.7;                % PSIA
MPR_MAX = 150 + 14.7;               % PSIA
ULTRAFILL_MAX = 3000 + 14.7;        % PSIA

REGULATOR_BACKPRESSURE = 16.7;      % PSIA

flowArray = [0.5,1,5,2];
% LPR G60, LPR G80, MPR G30, MPR G60, MPR G80, UF ME36
resSizeArray = [RES_SIZE_GALLON_60,RES_SIZE_GALLON_80, RES_SIZE_GALLON_30,RES_SIZE_GALLON_60,RES_SIZE_GALLON_80,RES_SIZE_GALLON_ME36];
resPressureArray = [LPR_MAX,LPR_MAX,MPR_MAX,MPR_MAX,MPR_MAX,ULTRAFILL_MAX];
resString = {'LPR M10 G60','LPR M10 G80','MPR M10 G30','MPR M10 G60','MPR M10 G80','ELITE AGM'};

ii = 1;
%%
d = strsplit(mfilename('fullpath'),filesep);
nd = strjoin(d(1:end-2),filesep);
dataTopLevel = [nd,filesep,'IVL_data',filesep];

load([dataTopLevel,'prototypes.mat']);

fields = fieldnames(prototype);
%%
for i=1:length(fields)
MF = fields{i};
dir_path = [dataTopLevel,MF,filesep];
mData = [dir_path,MF,'_modelData.mat'];
load(mData);
o2 = struct;

% for k=1:length(flowArray)
%             for j=1:length(resSizeArray)
% 
% mIn = [modelData.modelinput];
% strcmp({mIn.resString},resString{j})
% idx = strcmp({mIn.resString},resString{j}) & [mIn.flowRate] == flowArray(k);
mIn = [modelData.modelinput];
[configNameOptions,~,configIdx] = unique({mIn.resString});
[flowRateOptions,~,flowIdx] = unique([mIn.flowRate]);

for i = 1:length(configNameOptions)
    
for ii=1:length(flowRateOptions)
    idxes = find(flowIdx == ii & configIdx == i);
    
    lprTankOxygenSavings = modelData(idxes).resCoverage.cumulativeLitersDeliveredPowerOutageSeries * tankOxygenCostPerLiter;
    concentratorPowerCost = modelData(idxes).resCoverage.concentratorPowerUsageFillKWH * gridPowerCost;
    d = concentratorPowerCost / length(lprTankOxygenSavings);
    
    dd = repmat(d,length(lprTankOxygenSavings),1);
    ddd = cumsum([dd']);
    lprTankOxygenSavingsWithPowerCost = lprTankOxygenSavings - ddd;
    
    % store meta data
%     o2(ii).city =modelData(idxes(ii)).prototype.city;
%     o2(ii).country =modelData(idxes(ii)).prototype.country;
%     o2(ii).startDate =modelData(idxes(ii)).prototype.startDate;
%     o2(ii).id =modelData(idxes(ii)).prototype.id;
%     o2(ii).flowRate =modelData(idxes(ii)).modelinput.flowRate;
%     
%     %o2(ii).date = modelData(idxes(ii)).resCoverage.cumulativeLitersDeliveredPowerOutageDate';
%     o2(ii).o2Savings = lprTankOxygenSavings';
%     o2(ii).o2SavingsWithPowerCost = lprTankOxygenSavingsWithPowerCost';
%     o2(ii).o2LitersDelivered = modelData(idxes(ii)).resCoverage.cumulativeLitersDeliveredPowerOutageSeries'/1000;
%     o2(ii).tankSize = repmat(modelData(idxes(ii)).modelinput.resString,length(o2.o2LitersDelivered),1);
    
%     o2.city =modelData(idxes(ii)).prototype.city;
%     o2.country =modelData(idxes(ii)).prototype.country;
%     o2.startDate =modelData(idxes(ii)).prototype.startDate;
%     o2.id =modelData(idxes(ii)).prototype.id;
%     o2.flowRate =modelData(idxes(ii)).modelinput.flowRate;
    
    %o2(ii).date = modelData(idxes(ii)).resCoverage.cumulativeLitersDeliveredPowerOutageDate';
    o2.o2Savings = lprTankOxygenSavings';
    o2.o2SavingsWithPowerCost = lprTankOxygenSavingsWithPowerCost';
    o2.o2LitersDelivered = modelData(idxes).resCoverage.cumulativeLitersDeliveredPowerOutageSeries'/1000;
    o2.tankSize = repmat(modelData(idxes).modelinput.resString,length(o2.o2LitersDelivered),1);
    o2.flowRate = repmat(modelData(idxes).modelinput.flowRate,length(o2.o2LitersDelivered),1);
    
%     a=struct2table(o2);
%     a = table2cell(a);
%     for jj=1:length(a)
%         csvwrite_with_headers([dir_path,MF,'_lprTankSavings.csv'],a(jj,:),...
%             'headers',{'o2Savings','o2SavingsWithPowerCost','o2LitersDelivered','tankSize','flowRate'});
%     end
    tableName = regexprep(modelData(idxes).modelinput.resString,'[^\w'']','_');
    flowName = regexprep(num2str(modelData(idxes).modelinput.flowRate),'[^\w'']','_');
    writetable(struct2table(o2),[dir_path,MF,'_lprTankSavings_',tableName, 'F', flowName,'.csv']);
end
end
%writetable(struct2table(o2),[dir_path,MF,'_lprTankSavings.csv']);

% cc = cumsum([lprData.resCoverage.cumulativeLitersDeliveredPowerOutageDuration]);
% 
% cumKWH = concentratorPowerComsumption * (cc/60);
% 
% cumPowerCost = cumKWH * gridPowerCost;
% 
% lprTankOxygenSavings = modelData.resCoverage.cumulativeLitersDeliveredPowerOutageSeries * tankOxygenCostPerLiter;
% 
% concentratorPowerCost = modelData.resCoverage.concentratorPowerUsageFillKWH * gridPowerCost;
% 
% d = concentratorPowerCost / length(lprTankOxygenSavings);
% 
% dd = repmat(d,length(lprTankOxygenSavings),1);
% ddd = cumsum([dd']);
% lprTankOxygenSavingsWithPowerCost = lprTankOxygenSavings - ddd;
% 
% %%
% 
% o2 = struct;
% o2.date = modelData.resCoverage.cumulativeLitersDeliveredPowerOutageDate';
% o2.o2Savings = lprTankOxygenSavings';
% o2.o2SavingsWithPowerCost = lprTankOxygenSavingsWithPowerCost';
% o2.o2LitersDelivered = modelData.resCoverage.cumulativeLitersDeliveredPowerOutageSeries'/1000;
% o2.tankSize = repmat('LPR_AS10_G80',length(o2.o2LitersDelivered),1);
% 
% 
% % o2 = [lprData.resCoverage.cumulativeLitersDeliveredPowerOutageDate',...
% %     lprTankOxygenSavings',...
% %     lprTankOxygenSavingsWithPowerCost',...
% %     lprData.resCoverage.cumulativeLitersDeliveredPowerOutageSeries'/1000];
% tt = struct2table(o2);
% writetable(tt,[dir_path,MF,'_lprTankSavings.csv']);
% %csvwrite([dir_path,MF,'_lprTankSavings'],o2);

%%
figure;plot(modelData.resCoverage.cumulativeLitersDeliveredPowerOutageDate,lprTankOxygenSavings);

hold on;

plot(modelData.resCoverage.cumulativeLitersDeliveredPowerOutageDate,lprTankOxygenSavingsWithPowerCost);

legend({'Oxygen Delivered Savings over Cylinder [$]','Oxygen Delivered Savings over Cylinder with Power Cost [$]'},...
    'Location','Northoutside');

xlabel('Date');
ylabel('USD [$]');

grid on;
%%
figure;
plot(modelData.resCoverage.cumulativeLitersDeliveredPowerOutageDate,modelData.resCoverage.cumulativeLitersDeliveredPowerOutageSeries/1000);

xlabel('Date');
ylabel('Tank Oxygen Delivered [Liters, thousands]');
grid on;

%%

h = figure;
plot(modelData.cdf.TimeBin,lprData.cdf.CDF);
hold on;
plot(modelData.cdf.TimeBin,lprData.cdf.occuranceCDF);

legend({'TimeWeighted','Occurance'},'Location','northoutside');
ylim([0,1]);
xlabel('System Oxygen Outage [mins]');
ylabel('Cumulative Probability Density Function');
grid on;
grid minor;

end

