function [ outputStruct ] = parseJSONStruct( jsonstruct )
%UNTITLED4 Summary of this function goes here
%   Detailed explanation goes here

    
    outputStruct = struct;
    n = fieldnames(jsonstruct);
    
    for i=1:length(jsonstruct.(n{1}))
        
        for j=1:length(n)
            try
                if iscell(jsonstruct.(n{j}))
                    if ~isempty(jsonstruct.(n{j}){i})
                        outputStruct(i).(n{j}) = parse_json(jsonstruct.(n{j}){i});
                    end
                else
                    outputStruct(i).(n{j}) = jsonstruct.(n{j})(i);
                end

            catch ME
                outputStruct(i).(n{j}) = jsonstruct.(n{j}){i};
                disp(ME.identifier);
            end
        end
    end
end

