%% PATHS
addpath(genpath('../Pedox_data'));

%% 

pc=[0 5; 1 2 ; 0 4; 1 3];
%% CONSTANTS
RES_SIZE_GALLON_30 = .113562;       %   m^3
RES_SIZE_GALLON_60 = .227125;
RES_SIZE_GALLON_80 = .302833;

AIRSEP_MAX_PRESSURE_GENERATED = 52; % PSIA

LPR_MAX = 30 + 14.7;                % PSIA
MPR_MAX = 150 + 14.7;               % PSIA
ULTRAFILL_MAX = 3000 + 14.7;        % PSIA

REGULATOR_BACKPRESSURE = 16.7;      % PSIA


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

powerConstantsSuffix = '_powerConstants.mat';

%%

for i=1:length(fields)
    MF = fields{i};
    dir_path = [dataTopLevel,MF,filesep];
    powerCon = [dir_path,MF,powerConstantsSuffix];
    if (exist(powerCon,'file'))
        load(powerCon);
    else
        %default
        powerConstants = struct;
        powerConstants.uvlo = 200;%171.6
        powerConstants.ovlo = 253;
        powerConstants.minDuration = 0;%5; %minutes
        powerConstants.dataGapDuration = 5;
    end
    
    %%
    data = imFeed([dir_path,MF,'.csv']);
    %%
    parsedData = data;
    
    parsedData.timestamp = regexprep(parsedData.timestamp,'[T]',' ' );
    
    parsedData.timestamp = datetime(parsedData.timestamp,'InputFormat','yyyyMMdd HHmmss');
    
    idxToSkip = find(isnat(parsedData.timestamp) == 1);
    
    clear data;
    %%
    % remove bad data
    parsedData.timestamp(idxToSkip) = [];
    
    [d,i] = sort(parsedData.timestamp);
    
    v = parsedData.voltage(i);
    
    parsedData.timestamp = d;
    parsedData.voltage = v;
    
    d = diff(parsedData.voltage);
    labels = find(d == 0);

    parsedData.voltage(labels) = 0;

    %%
    powerStats = struct;
    idx = 1;
    for j=1:length(parsedData.timestamp) -1

        %powerStats(i).midpointTime = midpointtime(i);
        %powerStats(i).startTime = StartTime(i);
        %powerStats(i).stopTime = StopTime(i);
        timeFrame = minutes(parsedData.timestamp(j+1) - parsedData.timestamp(j));
        while (timeFrame > powerConstants.dataGapDuration)
            j = j +1;
            timeFrame = minutes(parsedData.timestamp(j+1) - parsedData.timestamp(j));
        end
        powerStats(idx).V_RMS = parsedData.voltage(j);
        powerStats(idx).duration = timeFrame;
        powerStats(idx).startTime = parsedData.timestamp(j);
        powerStats(idx).stopTime = parsedData.timestamp(j+1);

        if (parsedData.voltage(j) <= powerConstants.uvlo)
            powerStats(idx).status = -1;
        elseif (parsedData.voltage(j) >= powerConstants.ovlo)
            powerStats(idx).status = 1;
        else
            powerStats(idx).status = 0;
        end

        idx = idx + 1;
    end
    %%
    simplePowerTimeseries = struct;
    pc = [~abs([powerStats.status])',([powerStats.duration]./60)'];
    
    
    simplePowerTimeseries.powerCycle = pc;
    simplePowerTimeseries.startTime = [powerStats.startTime];
    simplePowerTimeseries.month = month([powerStats.startTime]);
    
    save([dir_path,MF,'_simplePowerTimeseries'],'simplePowerTimeseries');
    
    %%
    t = cumsum([powerStats.duration]);
    cutoffIdx = find(abs([powerStats.status]));
    if ~isempty(cutoffIdx)
        pb = [];
        [b, n, idx] = RunLength_M(cutoffIdx - (1:length(cutoffIdx)));
        
        for kk=1:length(idx)
            %pb(kk) = sum(t(cutoffIdx(idx(kk):idx(kk)+n(kk)-1)));
            %pb(kk) = abs(diff(t(cutoffIdx(idx(kk))),t(cutoffIdx(idx(kk)+n(kk)-1))));
            pb(kk) = abs(t(cutoffIdx(idx(kk)+n(kk)-1)) - t(cutoffIdx(idx(kk))));
        end
        totalMinutes_pb = sum(pb);
        
        inc = 400;
        %l = 0.1:inc:max(pb);
        l = linspace(0.1,max(pb),inc);
        TimeBin = linspace(0.1,max(pb),inc);
        h = histogram(pb,inc);
        %                             TimeBin = linspace(0.1,max(pb),length(l));
        %                             h = histogram(pb,length(l));
        
        counts = h.Values;
        bin_width = diff(TimeBin);
        tt = [TimeBin,TimeBin(end)+5];
        c = histogram(pb,tt,'normalization','cdf');
        occuranceCDF = c.Values;
        close all;
        
        PDF = counts .* TimeBin ./ totalMinutes_pb;
        CDF = cumsum(PDF);
    else
        pb = 0;
        totalMinutes_pb = 1;
        PDF = 0;
        CDF = 0;
        occuranceCDF = 0;
    end
    
    cdf = struct;
    cdf.PDF = PDF;
    cdf.CDF = CDF;
    cdf.occuranceCDF = occuranceCDF;
    cdf.TimeBin = TimeBin;
    
    save([dir_path,MF,'_powerCDF'],'cdf');
    %%
    figure0 = figure;
    
    % Create axes
    axes1 = axes('Parent',figure0);
    hold(axes1,'on');
    
    % Create multiple lines using matrix input to plot
    plot1 = plot(cdf.TimeBin,[cdf.CDF;cdf.occuranceCDF]);
    set(plot1(1),'DisplayName','TimeWeighted');
    set(plot1(2),'DisplayName','Occurance');
    
    % Create xlabel
    xlabel('Power Outage [mins]','FontSize',20);
    
    % Create ylabel
    ylabel('Cumulative Probablity Density Function','FontWeight','bold',...
        'FontSize',20);
    
    box(axes1,'on');
    grid(axes1,'on');
    % Set the remaining axes properties
    set(axes1,'FontSize',14);
    % Create legend
    legend1 = legend(axes1,'show');
    set(legend1,'Orientation','horizontal','Location','northoutside',...
        'FontSize',20);
    
    %%
    figure1 = figure;
    
    % Create axes
    axes1 = axes('Parent',figure1);
    hold(axes1,'on');
    
    % Create plot
    plot(parsedData.timestamp,parsedData.voltage);
    
    % Create ylabel
    ylabel('VOLTAGE [AC RMS]','FontSize',11);
    
    % Uncomment the following line to preserve the Y-limits of the axes
    % ylim(axes1,[0 260]);
    box(axes1,'on');
    % Set the remaining axes properties
    set(axes1,'XGrid','on','YGrid','on');

    
end
    