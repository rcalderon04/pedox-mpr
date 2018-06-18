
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
    
    for ii=1:length(flowRateOptions)
        idxes = find(flowIdx == ii);
        %idxes = find(configIdx == ii);
        combined(ii).city =modelData(idxes(ii)).prototype.city;
        combined(ii).country =modelData(idxes(ii)).prototype.country;
        combined(ii).startDate =modelData(idxes(ii)).prototype.startDate;
        combined(ii).id =modelData(idxes(ii)).prototype.id;
        combined(ii).flowRate =modelData(idxes(ii)).modelinput.flowRate;
               
        for j=1:length(idxes)
            tableName = regexprep(modelData(idxes(j)).modelinput.resString,'[^\w'']','_');
            
            combined(ii).(tableName) =modelData(idxes(j)).resCoverage.resCoveragePercent;
        end
    end
    
    writetable(struct2table(combined),[dir_path,MF,'_modelCPDF_W_RES_SIZE.csv']);
end