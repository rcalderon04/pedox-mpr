%%
gridPowerCost = 0.19; % $/kWh
concentratorPowerConsumption = .5; %kW
tankOxygenCostPerLiter = 4.8 / 1000; % $ / L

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

%%
modelDataSuffix = '_modelData.mat';
combined = struct;
for i=1:length(fields)
    MF = fields{i};
    dir_path = [dataTopLevel,MF,filesep];
    load([dir_path,MF,modelDataSuffix]);
    
    mIn = [modelData.modelinput];
    [configNameOptions,~,configIdx] = unique({mIn.resString});
    [flowRateOptions,~,flowIdx] = unique([mIn.flowRate]);
    c=1;
    for j = 1:length(configNameOptions)
        for ii=1:length(flowRateOptions)
            idxes = find(flowIdx == ii & configIdx == j);
            
            lprTankOxygenSavings = modelData(idxes).resCoverage.cumulativeLitersDeliveredPowerOutageSeries * tankOxygenCostPerLiter;
            concentratorPowerCost = modelData(idxes).resCoverage.concentratorPowerUsageFillKWH * gridPowerCost;
            d = concentratorPowerCost / length(lprTankOxygenSavings);
            
            dd = repmat(d,length(lprTankOxygenSavings),1);
            ddd = cumsum([dd']);
            lprTankOxygenSavingsWithPowerCost = lprTankOxygenSavings - ddd;
            
            
            %idxes = find(configIdx == ii);
            combined(c).city =modelData(idxes).prototype.city;
            combined(c).country =modelData(idxes).prototype.country;
            combined(c).startDate =modelData(idxes).prototype.startDate;
            combined(c).id =modelData(idxes).prototype.id;
            combined(c).flowRate =modelData(idxes).modelinput.flowRate;
            
            tableName = regexprep(modelData(idxes).modelinput.resString,'[^\w'']','_');
            
            combined(c).configuration = tableName;
            combined(c).resCoverage = modelData(idxes).resCoverage.resCoveragePercent;
            combined(c).totalMinutesRecorded = modelData(idxes).resCoverage.totalMinutesRecorded;
            combined(c).tankLitersDelivered = modelData(idxes).resCoverage.cumulativeLitersDeliveredPowerOutage;
            combined(c).o2Savings = lprTankOxygenSavings(end);
            combined(c).o2SavingsWithPowerCost = lprTankOxygenSavingsWithPowerCost(end);
            combined(c).avgFillHoursPerWeek = modelData(idxes).resCoverage.avgFillHoursPerWeek;
            combined(c).tNoFlow = modelData(idxes).resCoverage.tNoFlow;
            combined(c).tNoPower = modelData(idxes).resCoverage.tNoPower;
            combined(c).tConcentratorOn = modelData(idxes).resCoverage.concentratorTimeOn;
            combined(c).dataType = 'model';
            %tableName = regexprep(modelData(idxes).modelinput.resString,'[^\w'']','_');
            %flowName = regexprep(num2str(modelData(idxes).modelinput.flowRate),'[^\w'']','_');
    
            %writetable(struct2table(combined),[dir_path,MF,'_CONFIG_POWER_MODEL_W_RES_SIZE_',tableName, 'F', flowName,'.csv']);
            c = c + 1;
            %         for j=1:length(idxes)
            %             tableName = regexprep(modelData(idxes(j)).modelinput.resString,'[^\w'']','_');
            %
            %             combined(ii).(tableName) =modelData(idxes(j)).resCoverage.resCoveragePercent;
            %         end
        end
    end
    
    writetable(struct2table(combined),[dir_path,MF,'_CONFIG_POWER_MODEL_W_RES_SIZE.csv']);
end