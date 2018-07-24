
[filename,dirPath] = uigetfile();

data = importfile([dirPath,filesep,filename]);

parsedData = data;

parsedData.Timestamp = regexprep(parsedData.Timestamp,'[T]',' ' );

parsedData.Timestamp = datetime(parsedData.Timestamp,'InputFormat','yyyyMMdd HHmmss');


clear data;

writetable(parsedData,['parsed_',filename]);