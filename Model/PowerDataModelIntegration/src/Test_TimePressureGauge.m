% Test TimePressureGauge
clear all
close all
clc
backpressure_min = 16.76;

[num txt raw]=xlsread('TestTimeRem');
pressure=num(:,7);
pressure=pressure(10:length(pressure));
idx = find(pressure > backpressure_min);
pressure = pressure(idx);
time=1:length(pressure);
time=time.*4;

[tremaining SLPM_flow V_O2_Stp PTankVec pCurrent]=estimateFlowLinear(0.0586, pressure, time, 20, backpressure_min)

time=1:length(tremaining);
time=time.*4;
time=time./60;
plot(time,tremaining)
grid on
hold on
% axis([0 100 0 100]);
% xend=find(tremaining==0);
% x=1:1:time(xend(1));
% y=time(xend(1)):-1:1
% plot(x,y);

% x=0:1:110;
% y=110:-1:0;
% plot(x,y)

time2=1:length(SLPM_flow)
time2=time2.*4
time2=time2./60
figure(2)
plot(time2,SLPM_flow)
grid on

pCurrent = pCurrent.*0.000145038;


% figure(3)
% plot(time,V_O2_Stp)
% grid on
% 
% figure(4)
% plot(time, PTankVec)