function [ pData ] = modifyPatientData( pData )
%UNTITLED2 Summary of this function goes here
%   Detailed explanation goes here

%patientData = importPatientDataset([dirPath,filename]);

pData.age = between(pData.patientinfosbirthdate,pData.patientinfosenrodate);
pData.age_months = calmonths(pData.age);

%% convert hours to MINUTES
pData.treatmentDurationMinutes = zeros(size(pData,1),1);
for i=1:size(pData,1)
    if (length(pData.oxygentherapyinhours{i}) == 1)
        pData.treatmentDurationMinutes(i) = pData.oxygentherapyinhours{i} * 60;
    else 
        t = regexp(pData.oxygentherapyinhours{i},'\d+(\.)?(\d+)?','match');
        if ~isempty(t)
            if (length(t) > 1)
                pData.treatmentDurationMinutes(i) = str2double(t{1}) * 60 + str2double(t{2});
            else
                pData.treatmentDurationMinutes(i) = str2double(t{1}) * 60;
            end
        else
            pData.treatmentDurationMinutes(i) = 0;
        end
    end
end
%% convert days to MINUTES
for i=1:size(pData,1)
    if (length(pData.oxygentherapyindays{i}) == 1)
        pData.treatmentDurationMinutes(i) = pData.oxygentherapyindays{i} * 24 * 60;
    else 
        t = regexp(pData.oxygentherapyindays{i},'\d+(\.)?(\d+)?','match');
        if ~isempty(t)
            if (length(t) > 1)
                pData.treatmentDurationMinutes(i) = (str2double(t{1}) * 24 * 60) + (str2double(t{2}) * 60);
            else
                pData.treatmentDurationMinutes(i) = (str2double(t{1}) * 24 * 60);
            end
        end
    end
end

enrollTime = datetime(pData.patientinfosadmtime,'InputFormat','HH:mm:ss.SSS+03') - hours(3);
pData.enrollDT = pData.patientinfosadmdate + timeofday(enrollTime);
pData.enrollDT.Format = 'MM/dd/uuuu HH:mm:ss.SSS';

pData.endTreatmentDT = pData.enrollDT + minutes(pData.treatmentDurationMinutes);

pData.oxygenDeliveryHigh = zeros(size(pData,1),1);
pData.oxygenDeliveryLow = zeros(size(pData,1),1);
for i=1:size(pData,1)
    if (pData.age_months(i) <= 1)
        pData.oxygenDeliveryHigh(i) = 1;   % L/min
        pData.oxygenDeliveryLow(i) = 0.5;   % L/min
    end
    if (pData.age_months(i) > 1 && pData.age_months(i) <= 24)
        pData.oxygenDeliveryHigh(i) = 2;   % L/min
        pData.oxygenDeliveryLow(i) = 1;   % L/min
    end
    if (pData.age_months(i) > 24 && pData.age_months(i) <= 48)
        pData.oxygenDeliveryHigh(i) = 4;   % L/min
        pData.oxygenDeliveryLow(i) = 1;   % L/min
    end
    if (pData.age_months(i) > 48)
        pData.oxygenDeliveryHigh(i) = 6;   % L/min
        pData.oxygenDeliveryLow(i) = 2.5;   % L/min
    end
end
end

