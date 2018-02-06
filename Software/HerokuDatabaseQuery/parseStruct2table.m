function [ T ] = parseStruct2table( sIN )
%UNTITLED2 Summary of this function goes here
%   Detailed explanation goes here

sOUT = struct;
n = fieldnames(sIN);
for i=1:length([sIN.(n{1})])
    for j=1:length(n)
        try
            if isstruct(sIN(i).(n{j}))
                if ~isempty(sIN(i).(n{j}))
                    sOUT(i).(n{j}) = struct2cell(sIN(i).(n{j}));
                    %outputStruct(i).(n{j}) = parse_json(jsonstruct.(n{j}){i});
                end
            else
                sOUT(i).(n{j}) = sIN(i).(n{j});
            end
        catch
            
        end
    end
    
end

T = struct2table(sOUT);

end

