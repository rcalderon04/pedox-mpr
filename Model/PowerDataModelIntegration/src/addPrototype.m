function [ structure ] = addPrototype( structure, topLevelName, varargin )
%UNTITLED3 Summary of this function goes here
%   Detailed explanation goes here

nvarargs = length(varargin);
if (~mod(nvarargs,2))
    
    if ~isfield(structure,topLevelName)
        structure.(topLevelName) = [];
    end
    
    for k=1:2:nvarargs
        structure.(topLevelName).(varargin{k}) = varargin{k+1};
    end
else
    
end

