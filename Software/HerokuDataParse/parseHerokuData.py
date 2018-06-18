# -*- coding: utf-8 -*-
"""
Created on Thu May 10 10:30:30 2018

@author: rcalderon
"""

import sys
import pandas as pd
import json


#sys.path.append('../HerokuDatabaseQuery')

with open('2018-05-10_JSON.txt') as infile:
    json.load(infile)
    
