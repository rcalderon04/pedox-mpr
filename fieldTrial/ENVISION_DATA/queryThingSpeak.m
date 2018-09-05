
cDir = pwd;

loadEnvisionLog;


% channelID = [124986,257571,259614,437715,470470];
% readKey = {'QGTKVT6F1VFSKXBJ','PWXB3XHGY9F2787M','0INU435ZX2V0Y1FF','XLZD6Q5XDPHR88KL','K67RSG2UP9EVIPC0'};
% channelName = {'env1','env2','env3','env4','env5'};


data = [];
for i=1:height(envisionLog)
    end_date = envisionLog.end_date(i);
    if end_date == string('')
        end_date = datetime('now','TimeZone','local');
    end
    
    repeated_start = true;
    
    while repeated_start

        [temp,time] = thingSpeakRead(envisionLog.channel_id(i),...
            'ReadKey',envisionLog.read_key{i},...
            'DateRange',[datetime(envisionLog.start_date(i),'TimeZone','local'),datetime(end_date)],...
            'OutputFormat','table',...
            'Timeout',20);

        if height(temp) == 8000
            repeated_start = true;
            end_date = temp.Timestamps(1);
            data = [temp;data];
        else
            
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
                mkdir(pDir);
            end
            writetable(uniqueData,[pDir,envisionLog.name{i},'.csv']);
            repeated_start = false;
        end
        
    end
    date = [];
    clear temp end_date
end