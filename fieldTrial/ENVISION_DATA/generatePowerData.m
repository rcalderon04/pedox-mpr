function [ output ] = generatePowerData( data )
%UNTITLED Summary of this function goes here
%   Detailed explanation goes here

data = data(1:end-1,:);

t = cumsum(minutes([data.duration]));

iidx = find(~(data.powerGood));
tNoPower = sum(minutes([data.duration(iidx)]));

powerOnIdx = find(data.voltage ~= 0);
tPower = sum(minutes(data.duration(powerOnIdx)));

nopoweridx = iidx';
t = (t)';

if ~isempty(nopoweridx)
        powerOutage = [];
        idxSeg = [];
        
        outageMatrix = findseq(double(data.powerGood));
        %may want to check that all VALUES are 0 (ie. power outage)
        % filter, get only oxygen outages
        fIdx = find(~outageMatrix(:,1));
        outageMatrix = outageMatrix(fIdx,:);
                    
        for kk=1:length(outageMatrix)
            idxSeg = [idxSeg,outageMatrix(kk,2):outageMatrix(kk,3)];
            
        end
        
        % REMOVED [1] minute OUTAGES, not sure why I added them in the
        % first place as they are just SINGLE points in time (ie. single
        % data point entry) with OUTAGE. 
        % compare all outages with 2+ length segments
        c = ismember(iidx,idxSeg);
        % combine to single array
        isolatedEvents = iidx(find(~c));
        
        smallOutage = [];
        for i=1:length(isolatedEvents)
            % reformat to match findseq output
            smallOutage(i,:) = [0,isolatedEvents(i),isolatedEvents(i),1];
        end
        
%         outageMatrix = [outageMatrix;smallOutage];
%         [~,nIdx] = sort(outageMatrix(:,2));
%         outageMatrix = outageMatrix(nIdx,:);
%         
%         for kk=1:length(outageMatrix)
%             powerOutage(kk) = sum(minutes(data(outageMatrix(kk,2):outageMatrix(kk,3),:).duration));
%         end
        
        powerOutage = outageMatrix(:,4);
        
        totalMinutes_poweroutage = sum(powerOutage);
        
        if (totalMinutes_poweroutage > 0)
            inc = 100000;
            %l = 0.1:inc:max(pb);
            l = linspace(0.1,max(powerOutage),inc);
            TimeBin_p = linspace(0.1,max(powerOutage),inc);
            h = histogram(powerOutage,inc);
            %                             TimeBin = linspace(0.1,max(pb),length(l));
            %                             h = histogram(pb,length(l));
            
            counts = h.Values;
            bin_width = diff(TimeBin_p);
            tt = [TimeBin_p,TimeBin_p(end)+5];
            c = histogram(powerOutage,tt,'normalization','cdf');
            powerOutageOccuranceCDF = c.Values;
            
            
            %power_PDF = counts .* TimeBin_p ./ totalMinutes_poweroutage;
            power_PDF = c.BinCounts .* TimeBin_p ./ totalMinutes_poweroutage;
            power_CDF = cumsum(power_PDF);
            runningOutage = cumsum(c.BinCounts .* TimeBin_p);
            
            %runningOutage_p = cumsum(counts .* TimeBin);
            close all;
            pb1 = powerOutage>0;
            
            power_std = std(powerOutage(pb1));
            power_mean = mean(powerOutage(pb1));
            power_median = median(powerOutage(pb1));
        else
            powerOutage = 0;
            totalMinutes_poweroutage = 0;cum
            power_PDF = 0;
            power_CDF = 0;
            powerOutageOccuranceCDF = 0;
            TimeBin_p = 0;
            %runningOutage_p = 0;
            power_median = 0;
            power_mean = 0;
            power_std = 0;
        end
        
    output = struct;
    
    output.CDF.CDF = power_CDF;
    output.CDF.PDF = power_PDF;
    output.CDF.occurance = powerOutageOccuranceCDF;
    output.CDF.timebin = TimeBin_p;
    output.CDF.outageSum = runningOutage;
    
    output.powerOutageSeg = outageMatrix;
    
    output.power.outage_std = power_std;
    output.power.outage_mean = power_mean;
    output.power.outage_median = power_median;
    output.power.tNoPower = totalMinutes_poweroutage;
    output.power.outageOccurances = length(powerOutage);
    
    output.power.tPower = tPower;
    output.power.tTotal = t(end);
    output.power.percentOutageTime = totalMinutes_poweroutage / output.power.tTotal * 100;
    
end

