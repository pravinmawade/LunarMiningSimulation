Build the program with "make" command.

Run the simulator with the parameters

-m = number of unload stations
-n = number of trucks
-t = simulation speed in percentage (1 - 100)

e.g.
./MineSimulator.exe -m 10 -n 50 -t 5

this runs the simulator at 5% speed which will take around 3hrs. The simulator speed applies to all the timings. 

You can stop the simulator any time by ctrl+c, which will stop the simulator and shows the metrics till that time.

The output of the simulator will be like following which is runs the simulator at 1%.

------------------------------------------------------------------------------
Truck No.       Trips   Mining Time     Travel Time     Waiting Time
------------------------------------------------------------------------------
50              18              1874            648             0
49              17              1945            612             0
48              17              1885            612             1
47              17              1871            612             4
46              17              1860            612             0
45              16              1936            576             0
44              17              1932            612             0
43              19              1801            684             4
42              17              1918            612             2
41              16              1829            576             0
40              19              1896            666             0
39              15              2009            540             1
38              17              1964            594             0
37              17              1863            612             4
36              17              1925            612             0
35              17              1829            612             1
34              17              1950            612             3
33              16              1978            594             0
32              19              1872            684             4
31              18              1912            648             0
30              16              1978            576             6
13              17              1876            612             0
12              17              1799            612             4
11              17              1871            612             2
10              16              1961            576             0
9               20              1830            720             0
8               18              1875            648             0
7               19              1818            684             2
6               16              1959            576             1
5               15              2016            558             1
4               17              1797            612             1
3               17              1944            612             0
2               16              1857            576             0
1               17              1903            612             3
14              18              1887            648             2
15              17              1811            612             3
16              18              1891            648             3
17              20              1746            720             2
18              16              1890            576             3
19              18              1811            648             0
20              16              1965            576             0
21              17              1941            612             0
22              18              1917            648             0
23              19              1752            684             0
24              17              1947            612             2
25              15              1914            540             0
26              17              1965            594             2
27              17              1887            612             1
28              19              1882            666             2
29              19              1807            684             1
--------------------------------------------------------------------------------------------

Total Trucks    Total Trips     Total Mining Time       Total Travel Time       Total Waiting Time
--------------------------------------------------------------------------------------------
50              862             94546                   30996                   65

***** Most Efficient Truck 9 *****


-------------------------------------------------------------------------------------------------------
Station No.     Trucks Unloaded         Max Waiting Time        Max Trucks in Waiting   Average Waiting Time
-------------------------------------------------------------------------------------------------------
10                      82                      5                       1                       3
9                       89                      5                       1                       3
8                       89                      5                       1                       3
7                       84                      6                       1                       3
6                       92                      4                       1                       3
5                       79                      6                       1                       3
4                       87                      6                       1                       3
3                       97                      4                       1                       3
2                       80                      6                       1                       3
1                       83                      6                       1                       3

Total Trucks Unloaded 862

***** Most Efficient Station 3 *****




