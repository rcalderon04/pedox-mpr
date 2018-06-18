

%%
loadNHData = 1;
loadIVLData = 0;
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

%MF1001017_CPDF_PB_W_RES_SIZE_DATA

%MF1001017_powerOutageMonth

usedLocations = zeros(length(fields));
markedLocations = cell(1,length(fields));

for i=1:length(fields)
    markedLocations{i} = prototype.(fields{i}).country;
end

[countries,startIdx,idx] = unique(markedLocations);

runningTable = table;
for i=1:max(idx)
    toUse = find(i == idx);
    fID = fields(toUse);
    for j=1:length(fID)
        filename = horzcat(dataTopLevel,fID{j},filesep,fID{j},'_modelCPDF_W_RES_SIZE.csv');
        d = importCPDF(filename);
        g(:,:,j) = table2array(d(:,6:end));
        
        filename = [dataTopLevel,fID{j},filesep,fID{j},'_powerOutageMonth.csv'];
        imTotalTime;
        totalTime(j) = sum(totalTimeRecorded);
        %t = table2struct(t);
        %totalTime(j) = sum(t.totalTimeRecorded);
        runningT(:,:,j) = g(:,:,j).*totalTime(j);
    end
    
    %% weighted sums for MULTIPLE prototypes at a location
    s = sum(runningT,3)./ sum(totalTime);
    d(:,6:end) = array2table(s);
    d.id = [];
    d.startDate = [];
    
    runningTable = [runningTable;d];
end

writetable(runningTable,[pwd,filesep,'weightedCPDF_PB_RES_SIZE_DATA.csv'])
