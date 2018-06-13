# -*- coding: utf-8 -*-
"""
Created on Thu Jan  5 16:28:59 2017

@author: rcalderon
"""
import urllib

import os
import psycopg2
import datetime
import re
import csv
import json
# NOTES: firewall can block connection (use RAPTOR)

#database_url = "postgres://pffhnojboyyawm:yQx0szHk4XSzLuka7huXQVBkGD@ec2-54-227-250-80.compute-1.amazonaws.com:5432/d48n88jfenehu6"

#database_url = "postgres://u8f2ec7utf3epj:pbbed19e2fd0dbf45c97a4f4a8db2fb8c8f0e7df7ff4b6ae38f429a4b4b4e2705@ec2-34-196-240-170.compute-1.amazonaws.com:5432/d8om0ia3aebnop"

# find database url with:
# heroku config --app APP_NAME                      in heroku dev enviornment (blooming-harbor-89565)
database_url = "postgres://u8f2ec7utf3epj:pbbed19e2fd0dbf45c97a4f4a8db2fb8c8f0e7df7ff4b6ae38f429a4b4b4e2705@ec2-34-235-18-143.compute-1.amazonaws.com:5432/d8om0ia3aebnop"

#SELECT id, data FROM "public"."DataReadings" WHERE data is not null Order By Id

#SELECT id,data FROM "public"."DataReadings" WHERE id > 200 AND data is not null Order By Id


#// filter by timestamp
#SELECT * FROM "public"."DataReadings" WHERE data ->> 'timestamp' > '20161019T170136' order by id desc

#// filter by KEY fields inside DATA table column
#SELECT * FROM "public"."DataReadings" WHERE data ?& array['flow','timestamp'] order by id desc

#// filter by DEVICE NAME
#Select * From "public"."DataReadings" WHERE identification ->> 'name' = 'pedox_electron_1' Order By Id Desc;

#Select * From "public"."DataReadings" WHERE event ->> 'id' = 'reset/lpr' order by id DESC;


def get_PEDOX_data(time_str,MF,sensors,mod=1):
    urllib.parse.uses_netloc.append("postgres")
    url = urllib.parse.urlparse(database_url)

    conn = psycopg2.connect(database=url.path[1:],
    user=url.username,
    password=url.password,
    host=url.hostname,
    port=url.port,
    sslmode="require")
    
    cur = conn.cursor()
    
    # for now we only have 1 table
    #cur.execute("SELECT * FROM pedoxes order by id")
    cur.execute("SELECT * FROM testtable order by id")
    records = cur.fetchall()
    colNames = [desc[0] for desc in cur.description]
    conn.close()
    return (records,colNames)

def PEDOX_to_file(records,colnames):
    d = datetime.date.today();
    f = open(d.isoformat() + '.csv','wt')
    writer = csv.writer(f,delimiter=',')
    writer.writerow(colnames)
    writer.writerows(records)
    f.close()
    
    rr = [i[1] for i in records]
    with open(d.isoformat() + '_JSON.txt','w') as outfile:
        json.dump(rr,outfile)


if __name__=='__main__':
    
    [r,col] = get_PEDOX_data(1,1,1,1)
    PEDOX_to_file(r,col)
    