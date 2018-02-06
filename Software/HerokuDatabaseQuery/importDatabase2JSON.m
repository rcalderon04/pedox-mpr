function [ jsonstruct ] = importDatabase2JSON( filename )
%import database CSV file, parse data into columns and save as JSON
%structure

    %% Requires DATA to be saved as CSV
    convertAllToCSV;
    %%
    jsonstruct = struct;
    jsonstruct.id = id;
    jsonstruct.identification = regexprep(identification,'''','"');
    jsonstruct.meta = regexprep(meta,'''','"');
    jsonstruct.data = regexprep(data,'''','"');
    jsonstruct.groups = groups;
    jsonstruct.event = regexprep(event,'''','"');
    jsonstruct.createdAt = createdAt;
    jsonstruct.updatedAt = updatedAt;

end

