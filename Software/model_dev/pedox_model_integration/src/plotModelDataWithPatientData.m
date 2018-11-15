function [ output_args ] = plotModelDataWithPatientData( modelData,powerData, dirPath )
%UNTITLED Summary of this function goes here
%   Detailed explanation goes here

h2 = figure;grid on;hold on;
plot(powerData.CDF.timebin,powerData.CDF.outageSum);
ylabel('Outage Summation [minutes]');
xlabel('Oxygen Outage [minutes]');
legend('MPR Model','Power Data','Location','best');
for i=1:length(modelData)
    cStruct(i) = catstruct(modelData(i).oxygen,modelData(i).modelinput);
    plot(modelData(i).CDF.performanceTimebin,modelData(i).CDF.performanceOutageSum);
    t = [' P=',num2str(cStruct(i).reservoirPressure),...
        ' F=',(cStruct(i).flowSetting{:})];
    L{i} = t;
    
end

legend(['Power Data',L],'Location','best');
saveas(h2,[dirPath,filesep,'performanceCDFsummation ALL',t,'.png']);

for i=1:length(modelData)
    cStruct(i) = catstruct(modelData(i).oxygen,modelData(i).modelinput);
    
    
    hh = figure;grid on;hold on;
    
    plot(modelData(i).CDF.performanceTimebin,modelData(i).CDF.performanceCDF);
    plot(powerData.CDF.timebin,powerData.CDF.CDF);
    ylabel('Cumulative Probabilty Density Function');
    xlabel('Oxygen Outage [minutes]');
    legend('MPR Model','Power Data','Location','best');
    t = [' P=',num2str(cStruct(i).reservoirPressure),...
        ' F=',(cStruct(i).flowSetting{:})];
    title([cStruct(i).resString,...
        t]);
    
    saveas(hh,[dirPath,filesep,'performanceCDF',t,'.png']);
    
    h1 = figure;grid on;hold on;
    
    plot(modelData(i).CDF.performanceTimebin,modelData(i).CDF.performanceOutageSum);
    plot(powerData.CDF.timebin,powerData.CDF.outageSum);
    ylabel('Outage Summation [minutes]');
    xlabel('Oxygen Outage [minutes]');
    legend('MPR Model','Power Data','Location','best');
    t = [' P=',num2str(cStruct(i).reservoirPressure),...
        ' F=',(cStruct(i).flowSetting{:})];
    title([cStruct(i).resString,...
        t]);
    
    saveas(h1,[dirPath,filesep,'performanceCDFsummation',t,'.png']);
    close all;
    %plot(modelData(i).CDF.performanceTimebin,modelData(i).CDF.performanceCDF);
    %plot(modelData(i).CDF.performanceTimebin,modelData(i).CDF.performanceOccurance);
    %ylabel('Cumulative Probabilty Density Function');
    %xlabel('Oxygen Outage [minutes]');
    %legend('TimeWeighted','Occurance','Location','best');
%     t = [' P=',num2str(cStruct(i).reservoirPressure),...
%         ' F=',num2str(cStruct(i).flowRate)];
%     title([cStruct(i).resString,...
%         t]);
    %saveas(hh,[dirPath,'performanceCDF',t,'.png']);
end
tt = struct2table(cStruct);

writetable(tt,[dirPath,filesep,'modelStats.csv']);



end

