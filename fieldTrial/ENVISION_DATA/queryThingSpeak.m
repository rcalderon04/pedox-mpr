
cDir = pwd;

%loadEnvisionLog;
envisionLog = loadEnvisionLog([cDir,filesep,'envisionLog.xlsx'],'Sheet1',2,12);


% channelID = [124986,257571,259614,437715,470470];
% readKey = {'QGTKVT6F1VFSKXBJ','PWXB3XHGY9F2787M','0INU435ZX2V0Y1FF','XLZD6Q5XDPHR88KL','K67RSG2UP9EVIPC0'};
% channelName = {'env1','env2','env3','env4','env5'};

[~,idx] = sort(envisionLog.city);
envisionLog = envisionLog(idx,:);

data = [];
for i=1:height(envisionLog)
    end_date = envisionLog.end_date(i);
    if end_date == string('')
        end_date = datetime('now');
    end
    
    repeated_start = true;
    
    while repeated_start

        
        [temp,info] = thingSpeakRead(envisionLog.channel_id(i),...
            'ReadKey',envisionLog.read_key{i},...
            'DateRange',[datetime(envisionLog.start_date(i),'TimeZone','local'),datetime(end_date,'TimeZone','local')],...
            'OutputFormat','table',...
            'Timeout',20);
        
        if iscell(temp.ACVOLTAGERMS(1))
            %idx = find(~cellfun(@isempty, temp.ACVOLTAGERMS));
            %temp1 = temp(idx,:);
             
            temp.ACVOLTAGERMS = cellfun(@(x)str2double(x), temp.ACVOLTAGERMS);
 
            temp.AVERAGEPOWERW = cellfun(@(x)str2double(x), temp.AVERAGEPOWERW);
 
            temp.POWERFACTOR = cellfun(@(x)str2double(x), temp.POWERFACTOR); 
            temp.LINEFREQUENCYHz = cellfun(@(x)str2double(x), temp.LINEFREQUENCYHz);
            temp.CRESTFACTOR = cellfun(@(x)str2double(x), temp.CRESTFACTOR);
           
        end

        if height(temp) == 8000
            
            repeated_start = true;
            end_date = temp.Timestamps(1);
            
            temp.source_channel_id = repmat(envisionLog.channel_id(i),height(temp),1);
            temp.source_name = repmat(envisionLog.name(i),height(temp),1);
         
            data = [temp;data];
            clear temp;
            
        else
            if isempty(data)
                data = temp;
                data.source_channel_id = repmat(envisionLog.channel_id(i),height(data),1);
                data.source_name = repmat(envisionLog.name(i),height(data),1);
            end
            % FILTER ON TIMESTAMPUTC as that was when the data was
            % recorded. Timestamps field is when data was collected in
            % cloud
            data.TIMESTAMPUTC = datetime(data.TIMESTAMPUTC);
            [~,idx] = unique(data.TIMESTAMPUTC);
            uniqueData = data(idx,:);
            [~,ii] = sort(uniqueData.TIMESTAMPUTC);
            uniqueData = uniqueData(ii,:);
            
            idxToSkip = find(uniqueData.TIMESTAMPUTC < envisionLog.start_date(i));
            idx =  find(isnat(uniqueData.TIMESTAMPUTC) == 1);
            idxToSkip = [idxToSkip;idx];
            idxToSkip = unique(idxToSkip);
            
            uniqueData(idxToSkip,:) = [];
            pDir = [cDir,filesep,'rawData',filesep,...
                envisionLog.city{i},filesep];
            if ~isdir(pDir)
                % data directory doesn't exist
                mkdir(pDir);
            else
                % data directory exists, check for preexisting DATA LOG for
                % location. Concatentate to existing file
                d = dir([pDir,'*_raw.csv']);
                if ~isempty(d)
                    % load EXISITING
                    % concatentate
                    oldData = loadExistingData([d.folder,filesep,d.name]);
                    oldData.Timestamps.TimeZone = 'local';
                    oldData = [oldData;uniqueData];
                    
                    [~,iidx] = unique(oldData.TIMESTAMPUTC);
                    holder = oldData(iidx,:);
                    [~,ii] = sort(holder.TIMESTAMPUTC);
                    clear uniqueData;
                    uniqueData = holder(ii,:);
                
                end
            end
            writetable(uniqueData,[pDir,envisionLog.city{i},'_raw','.csv']);
            repeated_start = false;
        end
        
    end
    data = [];
    clear temp end_date
end