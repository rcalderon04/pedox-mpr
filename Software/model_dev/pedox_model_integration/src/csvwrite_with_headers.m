
function csvwrite_with_headers(filename,data,varargin)
%CSVWRITE_WITH_HEADERS
% This function functions like the build in MATLAB function csvwrite but
% allows a row of headers to be easily inserted
%
% Inputs
%   **Required:
%   filename        - Output filename
%   data            - array of data or cell array
%   **OPTIONAL:
%   headers         - a cell array of strings containing the column headers. 
%                       The length must be the same as the number of columns in
%                       DATA. 
%   rowOffset       - row offset of the data 
%   columnOffset    - column offset of the data
%
%
% Outputs
%   None
%
%   NOTE:
%   header parameter must be included on first call to function for a
%   specific filename. CSVWRITE_WITH_HEADERS cannot insert HEADERS after
%   this initial WRITE
%
%   Author: Ryan Calderon
%   Date: 7.15.2014
%   Modified: 4.16.2015
%   Company: Intellectual Ventures Laboratory

%% INPUT parser
persistent p;
if isempty(p)
    p = inputParser;
    
    validataionFcn = @(x) isnumeric(x) || iscell(x) || ischar(x);
    addRequired(p,'filename',@ischar);
    addRequired(p,'data',validataionFcn);
    
    addParameter(p,'headers',[],@iscellstr);
    addParameter(p,'rowOffset',0,@isnumeric);
    addParameter(p,'columnOffset',0,@isnumeric);
    
    p.KeepUnmatched = true;
    
end
% Parse Inputs
parse(p,filename,data,varargin{:})
% Here is where we can handle bad inputs and show errors

% Store the inputs in local names
filename = p.Results.filename;
m = p.Results.data;
headers = p.Results.headers;
r = p.Results.rowOffset;
c = p.Results.columnOffset;


%% write the header string to the file

% Create file if it doesn't exist
if (~exist(filename,'file'))
    header_string = zeros(1,length(headers));
    if (~isempty(headers))
        %turn the headers into a single comma seperated string if it is a cell
        %array, 
        header_string = headers{1};
        for i = 2:length(headers)
            header_string = [header_string,',',headers{i}];
        end
        %if the data has an offset shifting it right then blank commas must
        %be inserted to match
        if r>0
            for i=1:r
                header_string = [',',header_string];
            end
        end
    end
    
    %write the string to a file
    try
        fid = fopen(filename,'w');
        fprintf(fid,'%s\r\n',header_string);
        fclose(fid);
    catch ME
        disp(ME.identifier);
        disp(ME.message);
    end
end

if iscell(m)
    try
        fid = fopen(filename,'a');
        for i = 1:length(m)
            if isnumeric(m{i})
                fprintf(fid,'%d,',m{i});
            elseif ischar(m{i})
                fprintf(fid,'%s,',m{i});
            end
        end
        fprintf(fid,'\r\n');
        fclose(fid);
    catch ME
        disp(ME.identifier);
        disp(ME.message);
    end
else
    % Call dlmwrite with a comma as the delimiter
    % Appended to file since it should be created already
    dlmwrite(filename, m,'-append','delimiter',',','roffset', r,'coffset',c);
end


