
% Steps:
% 
% Run queryDatabase.py
%     export data from POSTGRESQL database hosted on HEROKU
%     
% Run this script

addpath(genpath('./libraries'));

d = dir('*.csv');

for i=1:length(d)
    fName = regexp(d(1).name,'(.*).csv','tokens');
    filePath = [pwd,filesep,d(i).name];
    
    
    jsonStruct = importDatabase2JSON(filePath);
    
    outputStruct = parseJSONStruct(jsonStruct);
    
    save([fName{:}{:},'_formated.mat'],'outputStruct');

    t = parseStruct2table(outputStruct);
    
    writetable(t,[fName{:}{:},'_formated.csv']);
end