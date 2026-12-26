autowatch=0; inlets=1; outlets=8;
mgraphics.init();mgraphics.relative_coords=0;mgraphics.autofill=0;
var kits=["Init", "Bit Glitch", "Black Lodge", "BrainPrance", "ClassAct", "Crunchy", "Crunnock", "Crushed Kit", "Darkroom", "Decay Refusal", "DiscoBiscuits", "Drive Pig", "Drum and Bleep", "Electroshock", "FMild", "Foul Ogre", "Genau", "Glitch Starter", "Good Old Days", "Heavy Dirty", "Hi Mum", "HighDive", "Industry", "JustDrive", "KickSatur8", "Mainframe", "Metalwork", "Molten Face", "Neuron Misfire", "OG", "Peanut Brittle", "Quick Punch", "Really Like", "Remote Viewer", "Robot Language", "Rowlands Rat", "SIiplified", "ScoopyMids", "Sharp Sticks", "SlipperyFeet", "Sooper", "Speed Up", "Spite Caverm", "Techstep", "Tensoon", "TheMachine", "Throwback", "TractorBeam", "Traplanta", "Tuned909", "Waverunner", "Witch Please", "Zero2"], initKit=0;
/* own presets: 84 values each for parameters 0-83, based on the empty Init preset */
var ownKits={
"Init":[0.0,31.0,1.8,0.45,0.32,0.5,0.13,0.2,2.0,0.0,1.4,0.6,0.58,1.0,0.05,1.65,0.4,1.0,0.0,50.0,0.5,1.0,0.17,0.8,0.26,-0.39,0.13,0.12,0.16,0.81,5080.0,9040.0,209.0,-0.09,0.0,0.0,3000.0,7000.0,1.5,0.25,204.0,-0.39,0.29,0.0,0.0,0.0,0.07,0.62,0.14,1.0,0.0,0,0,0.0,0.8,0.2,0,0,0.0,1.0,-0.1,0,0,0.0,1.0,0.3,0,0,0.0,1.0,-0.3,0,0,0.0,1.0,0.1,0,0,0.0,0.0,0.0,0.0,0.0,0.0],
"Deep Sub [kkm]":[1,26,3,0.95,-0.4,0.22,0.09,0.16,0,2,3,0.75,0.25,0.4,0.09,1.2,0.1,0,2,48,0.35,0,0.2,2,0.22,-0.1,0.2,0.2,0.06,0.42,6500,13000,320,0.35,2,0,2600,6200,1.9,0.3,190,0.2,0.4,0,2,0,0.2,0.45,0.2,1.01,0,0,0,0,0.79,0.2,0.03,0.03,0,1.73,-0.1,0.03,0.04,0,1.09,0.3,0.02,0.01,0,1.31,-0.3,0,0.04,0,1.01,0.1,0.05,0.05,0,0,0,1.5,0,0],
"Club Tight [kkm]":[4,33,0.6,0.3,0.3,0.6,0.06,0.32,2,3,1,0.28,0.6,0.9,0.04,2.2,0.2,1,3,54,0.55,2,0.13,0.5,0.18,0.05,0.35,0.1,0.05,0.26,7200,15000,360,0.3,4,0,3600,8000,1.1,0.18,260,0.1,0.2,0,4,1,0.3,0.6,0.16,0.79,0,0,0,0,0.72,0.2,0,0.01,0,0.7,-0.1,0,0.02,0,0.82,0.3,0.02,0,0,0.99,-0.3,0,0.02,0,0.83,0.1,0.04,0.03,0,0.08,0,0,0,1],
"Lo-Fi Dust [kkm]":[15,30,2.5,0.32,-0.6,0.35,0.1,0.15,1,14,3,0.35,0.2,0.6,0.07,1.2,0.15,0,13,50,0.3,1,0.16,1.5,0.2,0,0.08,0.35,0.08,0.3,3200,6800,240,0.2,8,0,1700,3800,1.2,0.25,170,0.1,0.35,0,7,2,0.4,0.3,0.14,1.31,0,0,0,0,1.04,0.2,0.02,0.02,0,0.95,-0.1,0.02,0.03,0,1.29,0.3,0.03,0.01,0,1.66,-0.3,0,0.03,0,1.76,0.1,0.05,0.04,0,0.22,3,1,1,-4],
"Acid Room [kkm]":[6,32,0.8,0.38,0.45,0.55,0.09,0.4,2,25,1,0.32,0.7,0.9,0.06,3.2,0.45,2,24,55,0.65,2,0.12,0.4,0.24,0.15,0.45,0.15,0.07,0.45,5800,12500,440,0.05,6,0,3200,7500,1.4,0.2,330,-0.1,0.15,0,6,4,0.35,0.55,0.22,1.17,0,0,0,0,1.0,0.2,0.06,0.02,0,0.85,-0.1,0.05,0.03,0,0.98,0.3,0.03,0.01,0,1.11,-0.3,0.02,0.03,0,0.65,0.1,0.12,0.03,0,0.18,1,0,1,0],
"Minimal Click [kkm]":[0,36,0,0.16,0.75,0.7,0.03,0.25,2,0,0.2,0.14,0.85,1.2,0.025,1.6,0,1,1,62,0.7,3,0.05,0.1,0.07,0.3,0.7,0.05,0.025,0.12,9000,17500,520,0.5,3,0,5200,9500,0.5,0.08,420,0.2,0,0,3,3,0.1,0.75,0.06,0.95,0,0,0,0,1.22,0.2,0.05,0.01,0,1.21,-0.1,0.04,0.02,0,1.4,0.3,0.04,0,0,1.5,-0.3,0,0.01,0,1.34,0.1,0.1,0.02,0,0,0,0,0,1.5],
"Hard Warehouse [kkm]":[9,29,0.3,0.55,0.6,0.85,0.12,0.6,1,31,0.5,0.45,0.8,1.3,0.08,4,0.4,2,30,52,0.6,4,0.17,0.3,0.35,0.2,0.4,0.1,0.08,0.5,6000,14500,300,0.4,9,0,3800,8500,1.8,0.35,240,0.25,0.1,0,9,1,0.6,0.55,0.24,0.98,0,0,0.01,0,0.6,0.2,0.03,0.05,0,0.68,-0.1,0.02,0.05,0,0.46,0.3,0.02,0.02,0,0.56,-0.3,0,0.05,0,0.48,0.1,0.05,0.06,0,0.38,2,1,1.5,-1],
"Trap Long [kkm]":[2,25,0.4,1.7,0.35,0.45,0.05,0.3,0,2,1,0.6,0.5,0.7,0.06,2.4,0.1,0,4,57,0.6,3,0.11,0.2,0.21,0.25,0.55,0.05,0.04,0.35,8200,17000,480,0.35,1,0,4200,9000,2.2,0.25,300,0.2,0.25,0,1,1,0.25,0.7,0.2,0.77,0,0,0,0,0.56,0.2,0.02,0.02,0,0.87,-0.1,0.02,0.04,0,0.77,0.3,0.02,0,0,0.81,-0.3,0,0.04,0,0.77,0.1,0.04,0.05,0,0.12,0,1,0,1.5],
"House Warm [kkm]":[3,33,1.2,0.36,0.05,0.45,0.08,0.26,2,13,1.5,0.38,0.4,0.7,0.06,1.6,0.2,1,2,52,0.5,1,0.15,0.8,0.23,-0.05,0.25,0.2,0.07,0.38,5400,12000,280,0.15,2,0,2900,7000,1.6,0.28,210,-0.05,0.3,0,2,0,0.35,0.5,0.21,0.76,0,0,0,0,0.7,0.2,0.03,0.03,0,0.73,-0.1,0.02,0.04,0,0.77,0.3,0.02,0.01,0,1.0,-0.3,0,0.04,0,0.72,0.1,0.04,0.06,0,0.1,0,1,-0.5,0],
"Electro Zap [kkm]":[48,34,0.2,0.3,0.7,0.6,0.05,0.75,2,60,0.3,0.26,0.8,1,0.05,6,0.7,2,70,60,0.75,2,0.1,0.2,0.16,0.1,0.65,0.08,0.045,0.24,6800,15500,610,-0.2,12,1,4000,8800,0.9,0.15,520,-0.3,0.05,1,12,4,0.7,0.7,0.16,1.23,0,0,0,0,1.15,0.2,0.07,0.02,0,0.95,-0.1,0.04,0.02,0,1.49,0.3,0.04,0.01,0,0.82,-0.3,0.02,0.02,0,0.86,0.1,0.12,0.03,0,0.1,1,0,0.5,1],
"Soft Haze [kkm]":[1,31,12,0.5,-0.7,0.18,0.14,0.1,0,1,14,0.8,0.15,0.25,0.12,0.7,0.05,0,1,47,0.25,0,0.24,12,0.4,0.1,0.1,0.55,0.12,0.75,3800,8500,210,0.45,1,0,1900,4200,3.6,0.6,150,0.3,0.55,0,1,3,0.3,0.3,0.3,1.1,0,0,0.01,0,0.81,0.2,0.06,0.08,0,1.55,-0.1,0.06,0.09,0,0.93,0.3,0.06,0.05,0,1.38,-0.3,0.04,0.1,0,0.94,0.1,0.1,0.1,0,0,0,0.5,-1,-1.5],
"Industrial Clank [kkm]":[72,28,0.2,0.4,0.5,0.9,0.1,0.5,1,104,0.2,0.5,0.9,1.4,0.09,-3.5,0.8,2,116,51,0.8,4,0.22,0.1,0.42,0.05,0.3,0.25,0.09,0.55,2800,11000,690,-0.35,18,1,2400,6500,2.4,0.5,610,-0.5,-0.05,1,20,4,0.9,0.35,0.35,1.16,0,0,0.01,0,0.85,0.2,0.05,0.06,0,1.11,-0.1,0.04,0.06,0,0.88,0.3,0.03,0.03,0,0.61,-0.3,0.03,0.06,0,1.11,0.1,0.08,0.07,0,0.3,4,0,1,-1],
"Broken Glitch [kkm]":[134,35,0,0.2,0.9,0.8,0.02,-0.4,2,146,0,0.18,1,1.3,0.03,-6,-0.6,2,158,66,0.9,3,0.06,0,0.12,0.2,0.8,0.02,0.03,0.16,7600,18000,780,-0.1,22,1,6000,9800,0.6,0.1,740,-0.2,-0.2,1,17,2,0.85,0.85,0.07,0.97,0,0,0,0,0.94,0.2,0.1,0.01,0,1.16,-0.1,0.08,0.02,0,1.85,0.3,0.07,0.01,0,0.87,-0.3,0.05,0.02,0,1.9,0.1,0.14,0.03,0,0.2,3,0,0,1],
"Robot Funk [kkm]":[46,35,0.2,0.28,0.55,0.6,0.04,0.45,2,57,0.4,0.24,0.7,1,0.05,4.5,0.35,2,25,58,0.7,2,0.11,0.2,0.19,0.12,0.55,0.1,0.05,0.28,7000,15000,560,0.1,10,1,4200,9000,1,0.18,470,-0.1,0.1,1,8,4,0.5,0.65,0.18,0.83,0,0,0,0,0.9,0.2,0.06,0.02,0,0.72,-0.1,0.03,0.02,0,0.92,0.3,0.03,0.01,0,1.01,-0.3,0.02,0.02,0,0.62,0.1,0.1,0.03,0,0.08,0,0.5,0,0.5],
"Night Drive [kkm]":[2,30,0.6,0.62,0.2,0.42,0.07,0.35,1,4,0.8,0.6,0.45,0.8,0.07,2,0.15,1,1,49,0.45,2,0.2,0.6,0.34,0.12,0.3,0.12,0.06,0.34,6800,14000,400,0.25,3,0,3400,7800,1.8,0.3,270,0.05,0.2,0,3,1,0.4,0.55,0.28,0.88,0,0,0,0,0.62,0.2,0.05,0.04,0,0.66,-0.1,0.04,0.06,0,0.8,0.3,0.03,0.01,0,0.89,-0.3,0.02,0.04,0,0.73,0.1,0.08,0.06,0,0.06,0,1,0,0.5],
"Laser Grid [kkm]":[59,38,0.1,0.24,0.8,0.65,0.06,0.9,2,81,0.2,0.3,0.9,1.1,0.07,8,0.6,2,92,64,0.8,3,0.08,0.1,0.14,0.08,0.75,0.05,0.035,0.2,8200,17000,700,-0.25,15,1,5200,9600,0.8,0.12,640,-0.35,0,1,15,4,0.85,0.8,0.12,1.15,0,0,0,0,1.04,0.2,0.09,0.02,0,1.17,-0.1,0.05,0.02,0,1.75,0.3,0.05,0.01,0,0.82,-0.3,0.03,0.03,0,0.93,0.1,0.13,0.03,0,0.1,1,0,0.5,1],
"Circuit Pop [kkm]":[13,36,0.4,0.22,0.35,0.5,0.04,0.3,2,15,0.6,0.22,0.55,0.8,0.04,3,0.2,1,14,60,0.6,1,0.1,0.4,0.15,0.02,0.4,0.15,0.045,0.22,7600,16000,500,0.4,5,0,4600,8800,0.8,0.14,380,0.15,0.15,0,5,0,0.45,0.7,0.15,0.97,0,0,0,0,1.25,0.2,0.04,0.02,0,1.12,-0.1,0.03,0.03,0,1.12,0.3,0.03,0.01,0,1.36,-0.3,0,0.02,0,0.97,0.1,0.07,0.04,0,0,0,0,0,1],
"Voltage [kkm]":[36,31,0.3,0.42,0.6,0.75,0.08,0.55,2,40,0.4,0.36,0.8,1.2,0.06,5,0.5,2,37,55,0.65,4,0.13,0.2,0.26,0.16,0.5,0.08,0.06,0.36,6200,14500,460,0.15,14,1,3600,8200,1.3,0.24,420,-0.05,0.1,1,11,1,0.7,0.7,0.2,1.02,0,0,0,0,0.79,0.2,0.05,0.02,0,0.88,-0.1,0.04,0.03,0,0.91,0.3,0.03,0.01,0,0.73,-0.3,0.02,0.03,0,0.82,0.1,0.07,0.04,0,0.24,1,0.5,0.5,0],
"Dub Chamber [kkm]":[1,28,2,0.7,-0.3,0.3,0.1,0.18,0,2,2,0.7,0.3,0.5,0.09,1.5,0.1,0,3,51,0.45,1,0.14,1,0.18,0.08,0.22,0.25,0.07,0.4,5000,10500,290,0.3,2,0,2300,5600,2.2,0.35,180,0.15,0.3,0,2,2,0.3,0.4,0.18,0.87,0,0,0,0,0.61,0.2,0.12,0.07,0,0.76,-0.1,0.14,0.08,0,0.84,0.3,0.08,0.03,0,0.92,-0.3,0.05,0.06,0,1.34,0.1,0.15,0.08,0,0.05,0,1.5,-0.5,-1],
"Dub Siren [kkm]":[2,27,1,0.8,-0.1,0.35,0.12,0.22,0,47,1,0.8,0.5,0.6,0.25,5,0.3,2,12,56,0.55,2,0.12,0.5,0.13,0.18,0.35,0.18,0.055,0.32,6000,12000,350,0.1,6,0,2800,6600,2,0.28,240,0,0.2,0,6,4,0.55,0.45,0.4,0.83,0,0,0,0,0.66,0.2,0.15,0.07,0,0.68,-0.1,0.12,0.07,0,0.89,0.3,0.07,0.03,0,0.89,-0.3,0.05,0.06,0,0.54,0.1,0.15,0.09,0,0.1,0,1,0,-0.5],
"Steppers [kkm]":[3,30,0.8,0.46,0.05,0.45,0.07,0.24,1,3,1,0.42,0.4,0.7,0.06,1.8,0.12,1,4,59,0.6,1,0.09,0.3,0.11,-0.1,0.3,0.1,0.045,0.26,6600,13500,330,0.35,1,0,3000,7000,1.5,0.22,210,0.2,0.2,0,1,3,0.45,0.5,0.13,0.87,0,0,0,0,0.65,0.2,0.08,0.04,0,0.89,-0.1,0.1,0.05,0,0.87,0.3,0.05,0.02,0,0.91,-0.3,0.02,0.04,0,0.79,0.1,0.12,0.06,0,0.08,0,1.5,0,0],
"Jungle Break [kkm]":[14,38,0.8,0.2,0.4,0.6,0.04,0.28,2,13,0.8,0.24,0.6,1,0.05,2.4,0.2,1,13,61,0.65,2,0.09,0.5,0.17,0.1,0.32,0.2,0.06,0.3,5600,11500,260,0.4,3,0,2700,6400,1.6,0.26,200,0.2,0.3,0,4,2,0.5,0.5,0.1,0.8,0,0,0,0,0.73,0.2,0.03,0.03,0,0.67,-0.1,0.02,0.03,0,0.67,0.3,0.02,0.02,0,0.79,-0.3,0,0.04,0,1.03,0.1,0.06,0.04,0,0.2,0,0.5,1,0],
"Roller 174 [kkm]":[3,37,0.3,0.19,0.5,0.7,0.035,0.34,2,4,0.5,0.26,0.65,1,0.05,2.6,0.2,1,2,63,0.7,4,0.1,0.2,0.2,0.14,0.45,0.08,0.04,0.22,7800,16500,420,0.45,2,0,4000,8600,1.2,0.18,290,0.2,0.15,0,3,3,0.25,0.7,0.08,1.15,0,0,0,0,0.88,0.2,0.02,0.02,0,1.07,-0.1,0.01,0.03,0,0.98,0.3,0.02,0.01,0,1.07,-0.3,0,0.03,0,1.06,0.1,0.05,0.03,0,0.15,1,0.5,0.5,1],
"Neuro Step [kkm]":[33,36,0.1,0.21,0.7,0.85,0.03,0.5,2,111,0.2,0.3,0.9,1.3,0.06,-4,0.7,2,35,64,0.8,4,0.08,0.1,0.22,0.2,0.6,0.05,0.035,0.2,8000,17000,640,0.05,16,1,4800,9200,1,0.16,560,-0.15,0,1,14,1,0.8,0.8,0.12,1.04,0,0,0,0,0.64,0.2,0.03,0.02,0,0.76,-0.1,0.02,0.03,0,0.77,0.3,0.03,0.01,0,0.5,-0.3,0.02,0.03,0,0.62,0.1,0.06,0.03,0,0.32,2,0.5,1,0.5],
"Liquid Air [kkm]":[1,36,0.8,0.23,0.2,0.45,0.04,0.22,2,1,2,0.45,0.35,0.5,0.07,1.4,0.1,0,1,60,0.5,1,0.1,0.7,0.24,0.12,0.35,0.3,0.055,0.38,7000,15500,360,0.45,1,0,3400,8000,2.6,0.25,230,0.25,0.3,0,1,3,0.4,0.6,0.16,0.9,0,0,0,0,0.92,0.2,0.05,0.06,0,0.99,-0.1,0.04,0.07,0,1.01,0.3,0.04,0.04,0,1.28,-0.3,0.03,0.08,0,1.09,0.1,0.08,0.08,0,0,0,0.5,-0.5,1],
"Garage Skip [kkm]":[4,35,0.5,0.25,0.3,0.55,0.05,0.3,2,5,0.7,0.28,0.5,0.9,0.05,2,0.15,1,3,62,0.75,3,0.07,0.2,0.12,0.05,0.5,0.12,0.04,0.28,7400,16000,450,0.3,4,0,3800,8400,1,0.16,310,0.1,0.15,0,3,4,0.2,0.6,0.1,0.77,0,0,0,0,0.72,0.2,0.04,0.02,0,1.06,-0.1,0.04,0.04,0,0.86,0.3,0.03,0.01,0,0.98,-0.3,0,0.03,0,0.77,0.1,0.08,0.04,0,0.05,0,1,0,1],
"Bunker 5AM [kkm]":[7,28,0.2,0.6,0.35,0.65,0.14,0.42,1,30,0.6,0.55,0.6,1,0.1,2.5,0.3,2,23,49,0.4,3,0.12,0.3,0.28,0.18,0.25,0.15,0.065,0.44,5200,11000,310,0.2,7,0,2600,6000,2.4,0.4,230,0.1,0.15,0,7,0,0.65,0.35,0.3,1.09,0,0,0.01,0,0.74,0.2,0.06,0.07,0,1.1,-0.1,0.06,0.07,0,0.93,0.3,0.04,0.03,0,0.82,-0.3,0.03,0.07,0,0.81,0.1,0.09,0.08,0,0.26,1,1,0,-1.5],
"Tribal Loop [kkm]":[2,34,1,0.3,0.1,0.4,0.06,0.2,1,1,0.4,0.4,0.3,0.6,0.035,1.9,0.05,1,1,65,0.3,0,0.14,0.2,0.08,-0.4,0.4,0.25,0.05,0.24,6400,12500,340,0.4,2,0,3100,7200,1.3,0.2,250,0.15,0.25,0,2,2,0.6,0.55,0.12,0.99,0,0,0,0,0.75,0.2,0.06,0.04,0,1.3,-0.1,0.05,0.05,0,0.85,0.3,0.03,0.02,0,0.98,-0.3,0.01,0.04,0,1.27,0.1,0.08,0.05,0,0.06,0,0.5,0.5,0],
"Rubber Band [kkm]":[13,29,1,0.42,0.1,0.4,0.16,0.62,1,14,0.8,0.36,0.4,0.8,0.12,5.5,-0.2,1,2,53,0.4,1,0.12,0.5,0.14,-0.25,0.3,0.3,0.05,0.24,5200,11500,300,0.25,5,0,2800,6800,1.2,0.2,230,0.05,0.25,0,5,4,0.15,0.4,0.2,1.02,0,0,0,0,0.75,0.2,0.07,0.03,0,0.89,-0.1,0.04,0.03,0,0.92,0.3,0.03,0.01,0,1.33,-0.3,0.02,0.03,0,0.54,0.1,0.1,0.04,0,0.06,0,0.5,0.5,0],
"Basement Tape [kkm]":[4,31,1.8,0.34,-0.3,0.4,0.08,0.2,1,3,2,0.4,0.3,0.6,0.07,1.4,0.1,0,14,51,0.42,0,0.18,1,0.24,0.05,0.15,0.3,0.07,0.34,4200,8800,270,0.3,3,0,2100,4800,1.5,0.28,190,0.15,0.35,0,3,1,0.45,0.35,0.18,1.16,0,0,0,0,0.94,0.2,0.04,0.04,0,1.9,-0.1,0.03,0.05,0,1.53,0.3,0.02,0.02,0,1.9,-0.3,0,0.04,0,1.34,0.1,0.05,0.05,0,0.26,3,2,0.5,-3],
"Chrome Heart [kkm]":[45,33,0.3,0.36,0.6,0.6,0.07,0.5,2,57,0.3,0.34,0.7,1,0.07,3.6,0.5,2,47,58,0.7,3,0.12,0.2,0.2,0.1,0.6,0.1,0.05,0.34,7400,16500,680,-0.2,11,1,4600,9000,1.6,0.2,480,-0.3,0.1,1,9,4,0.6,0.75,0.24,1.63,0,0,0,0,1.29,0.2,0.05,0.04,0,1.55,-0.1,0.04,0.05,0,1.83,0.3,0.03,0.02,0,1.38,-0.3,0.03,0.05,0,0.75,0.1,0.09,0.05,0,0.1,1,0.5,0,1],
"Wet Concrete [kkm]":[7,27,0.5,0.7,0.2,0.55,0.11,0.35,0,6,1,0.6,0.5,0.9,0.08,2,0.2,1,5,50,0.45,2,0.16,0.6,0.32,0.15,0.25,0.2,0.07,0.45,5000,11000,310,0.2,5,0,2500,6000,2.2,0.35,215,0.1,0.2,0,5,0,0.7,0.4,0.35,0.55,0,0,0.02,0,0.4,0.2,0.05,0.12,0,0.43,-0.1,0.06,0.14,0,0.69,0.3,0.03,0.06,0,0.81,-0.3,0.03,0.1,0,0.56,0.1,0.08,0.14,0,0.2,0,1.5,-0.5,-1],
"Pocket Rocket [kkm]":[24,37,0.2,0.17,0.6,0.7,0.03,0.42,2,26,0.3,0.17,0.7,1,0.03,3.4,0.3,2,25,63,0.65,2,0.07,0.15,0.1,0.05,0.55,0.08,0.03,0.16,8000,17000,560,0.3,7,0,5000,9300,0.6,0.1,430,0.05,0.05,0,8,3,0.55,0.8,0.07,1.46,0,0,0,0,1.55,0.2,0.05,0.01,0,0.86,-0.1,0.03,0.01,0,0.9,0.3,0.04,0,0,1.27,-0.3,0,0.01,0,0.84,0.1,0.08,0.02,0,0.12,2,0,1,1],
"Cold Storage [kkm]":[1,30,0.4,0.5,0.55,0.35,0.06,0.22,0,35,0.4,0.5,0.75,0.8,0.05,1.5,0.4,2,36,60,0.8,3,0.09,0.2,0.28,0.25,0.7,0.12,0.045,0.5,8600,18000,740,0.1,9,1,5400,9700,2.6,0.22,560,0.05,0.05,1,6,2,0.2,0.85,0.16,0.9,0,0,0,0,0.72,0.2,0.09,0.08,0,0.85,-0.1,0.07,0.09,0,1.11,0.3,0.05,0.04,0,1.12,-0.3,0.04,0.09,0,1.63,0.1,0.12,0.09,0,0.04,0,0,-1.5,2],
"Sub Station [kkm]":[1,24,1.5,1.25,-0.1,0.3,0.12,0.26,0,1,1.5,0.9,0.35,0.5,0.12,1.8,0.08,0,3,49,0.4,2,0.18,0.8,0.2,-0.05,0.25,0.15,0.05,0.3,7000,14000,340,0.35,2,0,3000,7000,1.4,0.2,220,0.15,0.3,0,2,1,0.55,0.5,0.2,0.66,0,0,0,0,0.47,0.2,0.05,0.03,0,0.58,-0.1,0.05,0.05,0,0.86,0.3,0.03,0.01,0,1.13,-0.3,0.01,0.03,0,0.75,0.1,0.07,0.05,0,0.1,0,2,0,0],
"Paper Cut [kkm]":[0,38,0,0.12,0.85,0.9,0.02,0.2,2,1,0.1,0.1,0.95,1.5,0.02,2.4,0.05,1,1,66,0.85,4,0.04,0.05,0.09,0.4,0.85,0.02,0.018,0.09,9500,18500,620,0.6,8,0,6200,9900,0.35,0.06,560,0.35,-0.1,0,10,3,0.7,0.95,0.045,1.0,0,0,0,0,1.55,0.2,0.06,0.02,0,0.82,-0.1,0.05,0.03,0,1.9,0.3,0.05,0.01,0,1.9,-0.3,0.02,0.02,0,1.43,0.1,0.09,0.03,0,0,0,-1,1,2],
"Neon Sweat [kkm]":[15,34,0.4,0.33,0.4,0.6,0.05,0.38,2,37,0.5,0.42,0.65,1,0.07,4.4,0.3,2,13,55,0.6,3,0.16,0.4,0.34,0.2,0.45,0.18,0.06,0.42,6400,14800,420,0.2,6,0,3700,8300,2,0.24,300,0.05,0.2,0,6,0,0.5,0.65,0.32,0.59,0,0,0,0,0.62,0.2,0.06,0.09,0,0.87,-0.1,0.03,0.12,0,0.64,0.3,0.03,0.03,0,0.93,-0.3,0.02,0.07,0,0.46,0.1,0.06,0.12,0,0.14,0,1.5,-0.5,1.5],
"Iron Lung [kkm]":[82,30,0.6,0.48,0.45,0.75,0.13,0.42,1,93,0.6,0.55,0.8,1.2,0.1,-2.5,0.6,2,71,48,0.7,4,0.2,0.4,0.38,0.12,0.35,0.2,0.08,0.48,4200,12000,520,-0.25,13,1,2800,7200,2.1,0.4,390,-0.4,0.05,1,13,4,0.75,0.25,0.3,1.2,0,0,0.01,0,1.45,0.2,0.04,0.06,0,1.18,-0.1,0.04,0.07,0,1.71,0.3,0.02,0.03,0,0.5,-0.3,0.03,0.06,0,1.31,0.1,0.07,0.08,0,0.34,3,1,0.5,-1],
"Glass Floor [kkm]":[1,35,0.8,0.28,0.5,0.3,0.04,0.18,2,46,0.5,0.7,0.4,0.5,0.03,0.8,0.25,0,57,67,0.55,1,0.14,0.3,0.12,-0.2,0.6,0.25,0.04,0.36,9000,18500,820,-0.05,4,1,6400,9800,2.8,0.14,780,-0.25,0.15,1,3,2,0.35,0.9,0.12,0.91,0,0,0,0,0.97,0.2,0.1,0.08,0,1.43,-0.1,0.08,0.08,0,1.9,0.3,0.06,0.05,0,1.12,-0.3,0.05,0.1,0,1.9,0.1,0.13,0.09,0,0,0,0,-1,2.5],
"Tape Ghost [kkm]":[2,29,6,0.44,-0.5,0.25,0.12,0.15,0,3,8,0.65,0.2,0.4,0.1,1,0.1,0,4,49,0.3,0,0.2,6,0.36,0.12,0.12,0.5,0.1,0.6,3400,7600,230,0.4,2,0,1800,4400,3,0.5,165,0.2,0.45,0,2,3,0.45,0.35,0.24,1.16,0,0,0.01,0,0.82,0.2,0.12,0.09,0,1.9,-0.1,0.12,0.1,0,1.23,0.3,0.09,0.05,0,1.8,-0.3,0.06,0.1,0,1.12,0.1,0.15,0.1,0,0.16,3,1,-0.5,-3],
"Kiosk Dub [kkm]":[3,28,1.4,0.58,-0.05,0.4,0.1,0.2,1,2,1.2,0.55,0.35,0.6,0.08,2.2,0.1,0,2,57,0.5,1,0.08,0.4,0.12,-0.3,0.3,0.12,0.04,0.3,6000,12500,300,0.35,2,0,2700,6400,1.8,0.26,200,0.15,0.3,0,2,1,0.3,0.4,0.2,0.72,0,0,0,0,0.54,0.2,0.14,0.05,0,0.99,-0.1,0.15,0.06,0,0.99,0.3,0.06,0.02,0,1.19,-0.3,0.04,0.05,0,0.77,0.1,0.15,0.06,0,0.08,0,2,-0.5,-1],
"Sunrise Set [kkm]":[2,33,0.9,0.38,0.1,0.5,0.07,0.26,2,13,1.2,0.44,0.4,0.7,0.06,2,0.2,1,1,56,0.5,2,0.13,0.6,0.26,0.1,0.35,0.28,0.06,0.46,6600,15500,340,0.4,2,0,3600,8600,2.4,0.26,240,0.2,0.3,0,1,1,0.35,0.6,0.26,0.6,0,0,0,0,0.68,0.2,0.05,0.06,0,0.54,-0.1,0.04,0.08,0,0.67,0.3,0.04,0.03,0,1.06,-0.3,0.02,0.07,0,0.74,0.1,0.07,0.09,0,0.06,0,1,-0.5,1.5],
"Echo Tunnel [kkm]":[5,31,0.6,0.4,0.2,0.5,0.07,0.3,1,24,0.6,0.3,0.6,0.9,0.06,3,0.3,1,12,58,0.6,2,0.09,0.3,0.14,0.05,0.45,0.1,0.04,0.22,7000,14500,400,0.25,5,0,3300,7600,1.2,0.18,280,0.05,0.2,0,5,4,0.4,0.55,0.16,0.79,0,0.02,0,0,0.75,0.2,0.15,0.08,0,0.66,-0.1,0.15,0.08,0,0.95,0.3,0.12,0.05,0,1.2,-0.3,0.1,0.07,0,0.61,0.1,0.15,0.08,0,0.1,0,0.5,0,0],
"Dust Devil [kkm]":[60,29,1,0.3,-0.35,0.7,0.1,-0.25,1,70,0.8,0.4,0.35,0.9,0.15,-3,0.45,2,80,46,0.35,4,0.14,0.9,0.12,-0.2,0.2,0.45,0.09,0.2,3600,9000,240,0.55,12,1,2200,5400,0.9,0.34,340,0.4,0.4,1,2,2,0.65,0.45,0.13,1.78,0,0,0,0,0.55,0.2,0.03,0.03,0,1.29,-0.1,0.03,0.04,0,0.63,0.3,0.02,0.02,0,1.08,-0.3,0.01,0.03,0,1.53,0.1,0.05,0.04,0,0.3,1,1,1,-1],
"Moon Boots [kkm]":[2,26,0.8,0.62,0.3,0.5,0.2,0.7,0,3,0.6,0.7,0.4,0.8,0.2,7,0.1,1,13,54,0.45,3,0.14,0.4,0.22,0.08,0.4,0.2,0.05,0.32,6200,13500,380,0.1,8,1,3200,7400,1.7,0.24,320,-0.1,0.2,1,4,3,0.25,0.55,0.15,0.71,0,0,0,0,0.51,0.2,0.1,0.05,0,1.08,-0.1,0.06,0.06,0,1.05,0.3,0.04,0.02,0,1.34,-0.3,0.03,0.04,0,0.82,0.1,0.1,0.05,0,0.08,0,1.5,0,0],
"Static Rain [kkm]":[138,34,0.2,0.24,0.8,0.7,0.03,0.3,2,150,0.2,0.24,0.9,1.1,0.05,-4.5,-0.4,2,142,62,0.8,4,0.09,0.1,0.18,0.3,0.75,0.04,0.03,0.4,6800,17500,850,0.3,20,1,4400,9600,1.8,0.3,680,0.1,-0.1,1,22,2,0.95,0.7,0.1,1.14,0,0,0,0,1.35,0.2,0.09,0.04,0,0.91,-0.1,0.07,0.05,0,1.66,0.3,0.07,0.03,0,1.09,-0.3,0.06,0.05,0,1.9,0.1,0.12,0.05,0,0.16,4,0,0.5,0.5],
"Velvet Hammer [kkm]":[4,32,2.2,0.46,0,0.7,0.09,0.34,1,5,1.8,0.5,0.35,0.8,0.08,2.1,0.15,1,3,51,0.45,1,0.19,1.2,0.27,-0.1,0.2,0.3,0.07,0.38,5000,10800,265,0.2,3,0,2600,6200,1.9,0.3,195,0,0.35,0,3,0,0.3,0.4,0.24,0.6,0,0,0,0,0.42,0.2,0.03,0.05,0,0.55,-0.1,0.03,0.06,0,0.7,0.3,0.02,0.02,0,0.98,-0.3,0.01,0.05,0,0.6,0.1,0.04,0.07,0,0.22,0,1.5,-1,-1],
"Final Boss [kkm]":[27,28,0.1,0.65,0.75,0.95,0.15,0.78,2,38,0.2,0.6,0.9,1.5,0.12,7.5,0.75,2,26,50,0.85,4,0.22,0.1,0.4,0.2,0.5,0.06,0.06,0.5,6600,16800,600,-0.05,17,1,4100,9200,2.6,0.35,450,-0.2,0,1,18,4,0.95,0.6,0.28,1.26,0,0,0.01,0,0.49,0.2,0.05,0.06,0,0.57,-0.1,0.04,0.08,0,0.56,0.3,0.03,0.02,0,0.45,-0.3,0.03,0.06,0,0.35,0.1,0.08,0.07,0,0.42,2,1.5,0.5,0.5]
};
for(var ownName in ownKits)if(ownName!=="Init")kits.push(ownName);
function ownKit(k){return ownKits.hasOwnProperty(kits[k])?ownKits[kits[k]]:null;}
var scan={"0":{"id":0,"name":"Body Wave","value":0.0,"lo":0.0,"hi":175.0,"display":"Sat Sin 0%","scale":1,"step":1,"unitstyle":0},"1":{"id":1,"name":"Pitch","value":31.0,"lo":12.0,"hi":119.0,"display":"G 1","scale":1,"step":1,"unitstyle":8},"2":{"id":2,"name":"Body Attack","value":1.7999999523162842,"lo":0.0,"hi":100.0,"display":"0.18 ms","scale":0.1,"step":0,"unitstyle":2},"3":{"id":3,"name":"Body Decay","value":0.25999999046325684,"lo":0.0,"hi":10.0,"display":"0.26 s","scale":1,"step":0,"unitstyle":1},"4":{"id":4,"name":"Transient Timbre","value":0.3199999928474426,"lo":-1.0,"hi":1.0,"display":"32","scale":100,"step":0,"unitstyle":1},"5":{"id":5,"name":"Transient Level","value":0.5,"lo":0.0,"hi":1.0,"display":"50","scale":100,"step":0,"unitstyle":1},"6":{"id":6,"name":"Mod Decay","value":0.12999999523162842,"lo":0.0,"hi":10.0,"display":"0.13 s","scale":1,"step":0,"unitstyle":1},"7":{"id":7,"name":"Mod Amount","value":0.20000000298023224,"lo":-1.0,"hi":1.0,"display":"20","scale":100,"step":0,"unitstyle":1},"8":{"id":8,"name":"Model","value":2.0,"lo":0.0,"hi":2.0,"display":"Classic9","scale":1,"step":1,"unitstyle":0},"9":{"id":9,"name":"Body Wave","value":0.0,"lo":0.0,"hi":175.0,"display":"Sat Sin 0%","scale":1,"step":1,"unitstyle":0},"10":{"id":10,"name":"Body Attack","value":1.399999976158142,"lo":0.0,"hi":100.0,"display":"0.14 ms","scale":0.1,"step":0,"unitstyle":2},"11":{"id":11,"name":"Body Decay","value":0.4099999964237213,"lo":0.0,"hi":10.0,"display":"0.41 s","scale":1,"step":0,"unitstyle":1},"12":{"id":12,"name":"Transient Timbre","value":0.5799999833106995,"lo":0.0,"hi":1.0,"display":"58","scale":100,"step":0,"unitstyle":1},"13":{"id":13,"name":"Transient Level","value":1.0,"lo":0.0,"hi":2.0,"display":"100","scale":100,"step":0,"unitstyle":1},"14":{"id":14,"name":"Mod Decay","value":0.05000000074505806,"lo":0.0,"hi":10.0,"display":"0.05 s","scale":1,"step":0,"unitstyle":1},"15":{"id":15,"name":"Pitch Mod","value":1.649999976158142,"lo":-10.0,"hi":10.0,"display":"165","scale":100,"step":0,"unitstyle":1},"16":{"id":16,"name":"Wave Mod","value":0.4000000059604645,"lo":-1.0,"hi":1.0,"display":"40","scale":100,"step":0,"unitstyle":1},"17":{"id":17,"name":"Model","value":1.0,"lo":0.0,"hi":2.0,"display":"Classic+","scale":1,"step":1,"unitstyle":0},"18":{"id":18,"name":"Body Wave","value":0.0,"lo":0.0,"hi":175.0,"display":"Sat Sin 0%","scale":1,"step":1,"unitstyle":0},"19":{"id":19,"name":"Pitch","value":50.0,"lo":12.0,"hi":119.0,"display":"D 3","scale":1,"step":1,"unitstyle":8},"20":{"id":20,"name":"Tone","value":0.5,"lo":0.0,"hi":1.0,"display":"50","scale":100,"step":0,"unitstyle":1},"21":{"id":21,"name":"Model","value":1.0,"lo":0.0,"hi":4.0,"display":"Classic9","scale":1,"step":1,"unitstyle":0},"22":{"id":22,"name":"Body Decay","value":0.17000000178813934,"lo":0.0,"hi":10.0,"display":"0.17 s","scale":1,"step":0,"unitstyle":1},"23":{"id":23,"name":"Snap Attack","value":0.800000011920929,"lo":0.0,"hi":100.0,"display":"0.08 ms","scale":0.1,"step":0,"unitstyle":2},"24":{"id":24,"name":"Snap Decay","value":0.25999999046325684,"lo":0.0,"hi":10.0,"display":"0.26 s","scale":1,"step":0,"unitstyle":1},"25":{"id":25,"name":"Body/Snap Mix","value":-0.38999998569488525,"lo":-1.0,"hi":1.0,"display":"-39","scale":100,"step":0,"unitstyle":1},"26":{"id":26,"name":"Snap Timbre","value":0.12999999523162842,"lo":0.0,"hi":1.0,"display":"13","scale":100,"step":0,"unitstyle":1},"27":{"id":27,"name":"Decay Shape","value":0.11999999731779099,"lo":0.0,"hi":1.0,"display":"12","scale":100,"step":0,"unitstyle":1},"28":{"id":28,"name":"Closed Decay","value":0.1599999964237213,"lo":0.0,"hi":10.0,"display":"0.16 s","scale":1,"step":0,"unitstyle":1},"29":{"id":29,"name":"Open Decay","value":0.8100000023841858,"lo":0.0,"hi":10.0,"display":"0.81 s","scale":1,"step":0,"unitstyle":1},"30":{"id":30,"name":"HPF Cutoff","value":5080.0,"lo":10.0,"hi":20000.0,"display":"5.08 kHz","scale":1,"step":0,"unitstyle":3},"31":{"id":31,"name":"LPF Cutoff","value":9040.0,"lo":10.0,"hi":20000.0,"display":"9.04 kHz","scale":1,"step":0,"unitstyle":3},"32":{"id":32,"name":"Tone Pitch","value":209.0,"lo":100.0,"hi":880.0,"display":"209 Hz","scale":1,"step":0,"unitstyle":3},"33":{"id":33,"name":"Tone/Noise Mix","value":-0.09000000357627869,"lo":-1.0,"hi":1.0,"display":"-9","scale":100,"step":0,"unitstyle":1},"34":{"id":34,"name":"Timbre","value":0.0,"lo":0.0,"hi":24.0,"display":"0","scale":1,"step":0,"unitstyle":1},"35":{"id":35,"name":"Model","value":0.0,"lo":0.0,"hi":1.0,"display":"Classic","scale":1,"step":1,"unitstyle":0},"36":{"id":36,"name":"Body Filter","value":3000.0,"lo":500.0,"hi":10000.0,"display":"3.00 kHz","scale":1,"step":0,"unitstyle":3},"37":{"id":37,"name":"Impact Filter","value":7000.0,"lo":500.0,"hi":10000.0,"display":"7.00 kHz","scale":1,"step":0,"unitstyle":3},"38":{"id":38,"name":"Body Decay","value":1.5,"lo":0.0,"hi":10.0,"display":"1.5 s","scale":1,"step":0,"unitstyle":1},"39":{"id":39,"name":"Impact Decay","value":0.25,"lo":0.0,"hi":10.0,"display":"0.25 s","scale":1,"step":0,"unitstyle":1},"40":{"id":40,"name":"Tone Pitch","value":204.0,"lo":80.0,"hi":880.0,"display":"204 Hz","scale":1,"step":0,"unitstyle":3},"41":{"id":41,"name":"Tone/Noise Mix","value":-0.38999998569488525,"lo":-1.0,"hi":1.0,"display":"-39","scale":100,"step":0,"unitstyle":1},"42":{"id":42,"name":"Impact/Body Mix","value":0.28999999165534973,"lo":-1.0,"hi":1.0,"display":"29","scale":100,"step":0,"unitstyle":1},"43":{"id":43,"name":"Model","value":0.0,"lo":0.0,"hi":1.0,"display":"Classic","scale":1,"step":1,"unitstyle":0},"44":{"id":44,"name":"Timbre","value":0.0,"lo":0.0,"hi":24.0,"display":"0","scale":1,"step":0,"unitstyle":1},"45":{"id":45,"name":"Model","value":0.0,"lo":0.0,"hi":4.0,"display":"Clap","scale":1,"step":1,"unitstyle":0},"46":{"id":46,"name":"Variation","value":0.07000000029802322,"lo":0.0,"hi":1.0,"display":"7","scale":100,"step":0,"unitstyle":1},"47":{"id":47,"name":"Timbre","value":0.6200000047683716,"lo":0.0,"hi":1.0,"display":"62","scale":100,"step":0,"unitstyle":1},"48":{"id":48,"name":"Decay","value":0.14000000059604645,"lo":0.0,"hi":2.0,"display":"0.14 s","scale":1,"step":0,"unitstyle":1},"49":{"id":49,"name":"Kick Level","value":1.0,"lo":0.0,"hi":2.0,"display":"100","scale":100,"step":0,"unitstyle":1},"50":{"id":50,"name":"Kick Panning","value":0.0,"lo":-1.0,"hi":1.0,"display":"C","scale":100,"step":0,"unitstyle":1},"51":{"id":51,"name":"Kick Delay","value":0.0,"lo":0.0,"hi":1.0,"display":"0","scale":100,"step":0,"unitstyle":1},"52":{"id":52,"name":"Kick Reverb","value":0.0,"lo":0.0,"hi":1.0,"display":"0","scale":100,"step":0,"unitstyle":1},"53":{"id":53,"name":"Kick Output","value":0.0,"lo":0.0,"hi":2.0,"display":"Main","scale":1,"step":1,"unitstyle":0},"54":{"id":54,"name":"Tom Level","value":0.800000011920929,"lo":0.0,"hi":2.0,"display":"80","scale":100,"step":0,"unitstyle":1},"55":{"id":55,"name":"Tom Panning","value":0.20000000298023224,"lo":-1.0,"hi":1.0,"display":"R20","scale":100,"step":0,"unitstyle":1},"56":{"id":56,"name":"Tom Delay","value":0.0,"lo":0.0,"hi":1.0,"display":"0","scale":100,"step":0,"unitstyle":1},"57":{"id":57,"name":"Tom Reverb","value":0.0,"lo":0.0,"hi":1.0,"display":"0","scale":100,"step":0,"unitstyle":1},"58":{"id":58,"name":"Tom Output","value":0.0,"lo":0.0,"hi":2.0,"display":"Main","scale":1,"step":1,"unitstyle":0},"59":{"id":59,"name":"Snare Level","value":1.0,"lo":0.0,"hi":2.0,"display":"100","scale":100,"step":0,"unitstyle":1},"60":{"id":60,"name":"Snare Panning","value":-0.10000000149011612,"lo":-1.0,"hi":1.0,"display":"L10","scale":100,"step":0,"unitstyle":1},"61":{"id":61,"name":"Snare Delay","value":0.5,"lo":0.0,"hi":1.0,"display":"50","scale":100,"step":0,"unitstyle":1},"62":{"id":62,"name":"Snare Reverb","value":0.5,"lo":0.0,"hi":1.0,"display":"50","scale":100,"step":0,"unitstyle":1},"63":{"id":63,"name":"Snare Output","value":0.0,"lo":0.0,"hi":2.0,"display":"Main","scale":1,"step":1,"unitstyle":0},"64":{"id":64,"name":"Hihat Level","value":1.0,"lo":0.0,"hi":2.0,"display":"100","scale":100,"step":0,"unitstyle":1},"65":{"id":65,"name":"Hihat Panning","value":0.30000001192092896,"lo":-1.0,"hi":1.0,"display":"R30","scale":100,"step":0,"unitstyle":1},"66":{"id":66,"name":"Hihat Delay","value":0.5,"lo":0.0,"hi":1.0,"display":"50","scale":100,"step":0,"unitstyle":1},"67":{"id":67,"name":"Hihat Reverb","value":0.5,"lo":0.0,"hi":1.0,"display":"50","scale":100,"step":0,"unitstyle":1},"68":{"id":68,"name":"Hihat Output","value":0.0,"lo":0.0,"hi":2.0,"display":"Main","scale":1,"step":1,"unitstyle":0},"69":{"id":69,"name":"Cymbal Level","value":1.0,"lo":0.0,"hi":2.0,"display":"100","scale":100,"step":0,"unitstyle":1},"70":{"id":70,"name":"Cymbal Panning","value":-0.30000001192092896,"lo":-1.0,"hi":1.0,"display":"L30","scale":100,"step":0,"unitstyle":1},"71":{"id":71,"name":"Cymbal Delay","value":0.5,"lo":0.0,"hi":1.0,"display":"50","scale":100,"step":0,"unitstyle":1},"72":{"id":72,"name":"Cymbal Reverb","value":0.5,"lo":0.0,"hi":1.0,"display":"50","scale":100,"step":0,"unitstyle":1},"73":{"id":73,"name":"Cymbal Output","value":0.0,"lo":0.0,"hi":2.0,"display":"Main","scale":1,"step":1,"unitstyle":0},"74":{"id":74,"name":"Perc Level","value":1.0,"lo":0.0,"hi":2.0,"display":"100","scale":100,"step":0,"unitstyle":1},"75":{"id":75,"name":"Perc Panning","value":0.10000000149011612,"lo":-1.0,"hi":1.0,"display":"R10","scale":100,"step":0,"unitstyle":1},"76":{"id":76,"name":"Perc Delay","value":0.5,"lo":0.0,"hi":1.0,"display":"50","scale":100,"step":0,"unitstyle":1},"77":{"id":77,"name":"Perc Reverb","value":0.5,"lo":0.0,"hi":1.0,"display":"50","scale":100,"step":0,"unitstyle":1},"78":{"id":78,"name":"Perc Output","value":0.0,"lo":0.0,"hi":2.0,"display":"Main","scale":1,"step":1,"unitstyle":0},"79":{"id":79,"name":"Waveshaper Level","value":0.0,"lo":0.0,"hi":1.0,"display":"0","scale":100,"step":0,"unitstyle":1},"80":{"id":80,"name":"Waveshaper Type","value":0.0,"lo":0.0,"hi":4.0,"display":"Saturate","scale":1,"step":1,"unitstyle":0},"81":{"id":81,"name":"EQ Low 80 Hz","value":0.0,"lo":-18.0,"hi":18.0,"display":"0.0 dB","scale":1,"step":0,"unitstyle":4},"82":{"id":82,"name":"EQ Mid 2.5 kHz","value":0.0,"lo":-18.0,"hi":18.0,"display":"0.0 dB","scale":1,"step":0,"unitstyle":4},"83":{"id":83,"name":"EQ High 12 kHz","value":0.0,"lo":-18.0,"hi":18.0,"display":"0.0 dB","scale":1,"step":0,"unitstyle":4}};
var soundOrder=[[8, 0, 2, 3, 4, 5, 7, 6, 1], [17, 9, 10, 11, 12, 13, 15, 14, 16], [21, 18, 19, 20, 23, 24, 26, 25, 22], [35, 34, 30, 31, 32, 33, 28, 29, 27], [43, 44, 36, 38, 37, 39, 40, 41, 42], [45, 46, 47, 48]], fxOrder=[1003, 1004, 1001, 1000, 1005, 1002, 1009, 1010, 1011, 1012, 1013, 1019], waveNames=["Sat Sin", "Triangle", "Square", "Square FM", "FM1", "FM3", "FM7", "FM11", "tzFM1", "tzFM3", "tzFM7", "tzFM11", "Glitch 1", "Glitch 2", "Glitch 3", "Glitch 4"], velocityTargets=[[["Level", 49, "level"], ["Wave Morph", 0, "morph"], ["Attack", 2, "time"], ["Body Dec", 3, "time"], ["Tr Tone", 4, "range"], ["Tr Level", 5, "range"], ["Mod Amt", 7, "range"], ["Mod Dec", 6, "time"], ["Pitch", 1, "note"], ["Dly Send", 51, "send"], ["Rev Send", 52, "send"], ["Shp Amt", 79, "send"], ["Dly Fdbk", 1000, "fxrange"], ["Dly Filter", 1005, "freq"], ["Dly Level", 1009, "level"], ["Rev Size", 1010, "range"], ["Rev Damp", 1011, "range"], ["Rev Level", 1019, "level"]], [["Level", 59, "level"], ["Wave Morph", 18, "morph"], ["Pitch", 19, "note"], ["Tone", 20, "range"], ["Snap Atk", 23, "time"], ["Snap Dec", 24, "time"], ["SnapTone", 26, "range"], ["Snap Mix", 25, "range"], ["Body Dec", 22, "time"], ["Dly Send", 61, "send"], ["Rev Send", 62, "send"], ["Shp Amt", 79, "send"], ["Dly Fdbk", 1000, "fxrange"], ["Dly Filter", 1005, "freq"], ["Dly Level", 1009, "level"], ["Rev Size", 1010, "range"], ["Rev Damp", 1011, "range"], ["Rev Level", 1019, "level"]], [["Level", 74, "level"], ["Variation", 46, "range"], ["Timbre", 47, "range"], ["Decay", 48, "time"], ["Dly Send", 76, "send"], ["Rev Send", 77, "send"], ["Shp Amt", 79, "send"], ["Dly Fdbk", 1000, "fxrange"], ["Dly Filter", 1005, "freq"], ["Dly Level", 1009, "level"], ["Rev Size", 1010, "range"], ["Rev Damp", 1011, "range"], ["Rev Level", 1019, "level"]], [["Level", 54, "level"], ["Wave Morph", 9, "morph"], ["Attack", 10, "time"], ["Body Dec", 11, "time"], ["Tr Tone", 12, "range"], ["Tr Level", 13, "range"], ["PitchMod", 15, "range"], ["Mod Dec", 14, "time"], ["Wave Mod", 16, "range"], ["Dly Send", 56, "send"], ["Rev Send", 57, "send"], ["Shp Amt", 79, "send"], ["Dly Fdbk", 1000, "fxrange"], ["Dly Filter", 1005, "freq"], ["Dly Level", 1009, "level"], ["Rev Size", 1010, "range"], ["Rev Damp", 1011, "range"], ["Rev Level", 1019, "level"]], [["Level", 64, "level"], ["Timbre", 34, "range"], ["HP Cut", 30, "freq"], ["LP Cut", 31, "freq"], ["Pitch", 32, "freq"], ["ToneMix", 33, "range"], ["CH Dec", 28, "time"], ["Shape", 27, "range"], ["Dly Send", 66, "send"], ["Rev Send", 67, "send"], ["Shp Amt", 79, "send"], ["Dly Fdbk", 1000, "fxrange"], ["Dly Filter", 1005, "freq"], ["Dly Level", 1009, "level"], ["Rev Size", 1010, "range"], ["Rev Damp", 1011, "range"], ["Rev Level", 1019, "level"]], [["Level", 64, "level"], ["Timbre", 34, "range"], ["HP Cut", 30, "freq"], ["LP Cut", 31, "freq"], ["Pitch", 32, "freq"], ["ToneMix", 33, "range"], ["OH Dec", 29, "time"], ["Shape", 27, "range"], ["Dly Send", 66, "send"], ["Rev Send", 67, "send"], ["Shp Amt", 79, "send"], ["Dly Fdbk", 1000, "fxrange"], ["Dly Filter", 1005, "freq"], ["Dly Level", 1009, "level"], ["Rev Size", 1010, "range"], ["Rev Damp", 1011, "range"], ["Rev Level", 1019, "level"]], [["Level", 69, "level"], ["Timbre", 44, "range"], ["Body Flt", 36, "freq"], ["Body Dec", 38, "time"], ["Imp Flt", 37, "freq"], ["Imp Dec", 39, "time"], ["Pitch", 40, "freq"], ["ToneMix", 41, "range"], ["Imp Mix", 42, "range"], ["Dly Send", 71, "send"], ["Rev Send", 72, "send"], ["Shp Amt", 79, "send"], ["Dly Fdbk", 1000, "fxrange"], ["Dly Filter", 1005, "freq"], ["Dly Level", 1009, "level"], ["Rev Size", 1010, "range"], ["Rev Damp", 1011, "range"], ["Rev Level", 1019, "level"]]];
var groups=[["Kick",0,8],["Tom",9,17],["Snare",18,26],["Hats",27,35],["Cymbal",36,44],["Perc",45,48],["Mix",49,78],["Main",79,83]];
var mixGroups=["Kick","Tom","Snare","Hats","Cym","Perc"];

var pads=[["Kick",36,60,"C1"],["Snare",38,62,"D1"],["Perc",39,71,"D#1"],["Tom",40,48,"E1"],["CH",42,64,"F#1"],["OH",46,67,"A#1"],["Cymbal",47,69,"B1"]];
var voices=["Kick","Snare","Perc","Tom","Closed Hat","Open Hat","Cymbal"];
var soundGroups=[0,2,5,1,3,3,4], mixIndex=[0,2,5,1,3,3,4];
var fxparams={"1000":{"id":1000,"fx":"delay","key":"feedback","name":"Feedback","value":50,"lo":0,"hi":99,"step":1,"labels":[],"unit":"%","mult":1,"display":"50 %"},"1001":{"id":1001,"fx":"delay","key":"time","name":"Time","value":500,"lo":1,"hi":3500,"step":1,"labels":[],"unit":"ms","mult":1,"display":"500 ms"},"1002":{"id":1002,"fx":"delay","key":"pingpong","name":"Ping-pong","value":0,"lo":0,"hi":1,"step":1,"labels":["Off","On"],"unit":"","mult":1,"display":"Off"},"1003":{"id":1003,"fx":"delay","key":"sync","name":"Sync","value":1,"lo":0,"hi":1,"step":1,"labels":["Off","On"],"unit":"","mult":1,"display":"On"},"1004":{"id":1004,"fx":"delay","key":"rate","name":"Rate","value":12,"lo":0,"hi":18,"step":1,"labels":["1 Bar","1/2 D","1/2","1/4 D","1/2 T","5/16","1/4","1/8 D","1/4 T","1/8","1/16 D","1/8 T","1/16","1/32 D","1/16 T","1/32","1/32 T","1/64","1/64 T"],"unit":"","mult":1,"display":"1/16"},"1005":{"id":1005,"fx":"delay","key":"filter","name":"Filter","value":20000,"lo":100,"hi":20000,"step":1,"labels":[],"unit":"Hz","mult":1,"display":"20000 Hz"},"1009":{"id":1009,"fx":"delay","key":"return","name":"Return","value":100,"lo":0,"hi":100,"step":1,"labels":[],"unit":"%","mult":1,"display":"100 %"},"1010":{"id":1010,"fx":"reverb","key":"size","name":"Size","value":0.5,"lo":0,"hi":1,"step":0.01,"labels":[],"unit":"%","mult":100,"display":"50.00 %"},"1011":{"id":1011,"fx":"reverb","key":"damp","name":"Damp","value":0.5,"lo":0,"hi":1,"step":0.01,"labels":[],"unit":"%","mult":100,"display":"50.00 %"},"1012":{"id":1012,"fx":"reverb","key":"predelay","name":"Predelay","value":0.5,"lo":0,"hi":1,"step":0.01,"labels":[],"unit":"%","mult":100,"display":"50.00 %"},"1013":{"id":1013,"fx":"reverb","key":"diffusion","name":"Diffusion","value":0.68,"lo":0,"hi":0.85,"step":0.01,"labels":[],"unit":"%","mult":100,"display":"68.00 %"},"1019":{"id":1019,"fx":"reverb","key":"return","name":"Return","value":100,"lo":0,"hi":100,"step":1,"labels":[],"unit":"%","mult":1,"display":"100 %"}};
var fxDefaults={};for(var fid in fxparams)fxDefaults[fid]=fxparams[fid].value;
function activeParam(id){return id>=1000?fxparams[id]:params[id];}
function fxformat(p,v){
 if(p.labels.length)return p.labels[Math.round(v-p.lo)]||p.display;
 var val=v*p.mult;
 return (Math.abs(val-Math.round(val))<1e-5?String(Math.round(val)):val.toFixed(2))+(p.unit?" "+p.unit:"");
}
function fxval(id,v){id=Number(id);if(ids().indexOf(id)>=0)lastSelected=id;v=Number(v);var p=fxparams[id];if(!p||!isFinite(v))return;p.value=clamp(v,p.lo,p.hi);p.display=fxformat(p,p.value);if(hitIds[id])dirtyHits();if(id===1003)showSync();}
var syncLabel="";
function syncactual(on,ms,capped){var t=Number(on)?"Delay / "+ms+" ms"+(Number(capped)?" MAX":""):"Delay";if(t===syncLabel)return;syncLabel=t;if(state.group===2)requestUI();}

function fxedit(id,v){lastSelected=id;var p=fxparams[id];if(!p||!isFinite(v))return;v=clamp(Math.round(v/p.step)*p.step,p.lo,p.hi);if(Math.abs(v-p.value)<1e-7)return;fxval(id,v);outlet(5,id,v);}

/* states saved before version 3.9 had Init at position 52; it is at position 0 now */
var oldKit=-1,oldKitUntil=0;
function kitFromOld(k,version){oldKit=k;oldKitUntil=Date.now()+5000;return k===52||version===5&&k===53?0:k<52?k+1:k;}
function newState(){return {v:7,kit:0,voice:0,edits:{},hats:{4:{},5:{}},group:0,page:0};}
var state=newState(), voiceBase=0, loadedHat=null;
function isHat(v){return v===4||v===5;}
function hatId(id){return (id>=27&&id<=35)||(id>=64&&id<=68);}
function bankFor(id){return isHat(state.voice)&&hatId(id)?state.hats[state.voice]:state.edits;}
function hatEditsExist(){return Object.keys(state.hats[4]).length||Object.keys(state.hats[5]).length;}

function anything(){}

var hostPatcher=typeof patcher!=="undefined"?patcher:(this.patcher||null),nativeObjects={},visibleNative={0:true,1:true,2:true,3:true,4:true,5:true,6:true,7:true,8:true},layoutSignature="",entryId=null,saveTask=null;
var presetDefaults={},baseStage={},capturingBase=false,baseTask=null;
function keyFor(id,voice){return hatId(id)&&voice===5?id+200:id;}
function idFor(key){return key>=227&&key<=268?key-200:key;}
function nativeObject(key){
 if(!hostPatcher)return null;
 if(!nativeObjects[key])try{nativeObjects[key]=hostPatcher.getnamed("PERC_N_"+key);}catch(e){}
 return nativeObjects[key]||null;
}
var entryFields={},entryPending={},entryTask=null;
var noEntry={35:1,43:1,1002:1,1003:1};
function dialValueForEntry(key){
 var o=key==="gain"?hostPatcher&&hostPatcher.getnamed("PERC_Gain"):nativeObject(Number(key));
 if(!o)return NaN;
 try{var v=o.getvalueof();if(Array.isArray(v)&&v.length===1)v=v[0];return typeof v==="number"?v:NaN;}catch(e){return NaN;}
}
function setEntryNow(key,value){
 var field=entryFields[key];if(!field||!isFinite(value))return;
 var current;try{current=field.getvalueof();if(Array.isArray(current))current=current[0];}catch(e){}
 if(typeof current==="number"&&Math.abs(current-value)<1e-7)return;
 try{field.message("set",value);}catch(e){}
}
function showEntry(key,on){
 key=String(key);if(key!=="gain"&&noEntry[idFor(Number(key))])return;
 if(!on){
  var old=entryFields[key];if(!old&&hostPatcher)try{old=hostPatcher.getnamed("PERC_Edit_"+key);}catch(e){}
  if(old)outlet(7,"script","hide","PERC_Edit_"+key);delete entryFields[key];delete entryPending[key];return;
 }
 if(!hostPatcher||entryFields[key])return;
 var field=null;try{field=hostPatcher.getnamed("PERC_Edit_"+key);}catch(e){}
 if(!field)return;
 entryFields[key]=field;setEntryNow(key,dialValueForEntry(key));
 outlet(7,"script","show","PERC_Edit_"+key);
}
function entryvalue(key,value){
 key=String(key);value=Number(value);if(!entryFields[key]||!isFinite(value))return;
 
 entryPending[key]=value;
 if(!entryTask){entryTask=new Task(flushEntries,this);entryTask.schedule(40);}
}
function flushEntries(){
 entryTask=null;var batch=entryPending;entryPending={};
 for(var k in batch)if(batch.hasOwnProperty(k))setEntryNow(k,batch[k]);
}
function setNative(key,v){var o=nativeObject(key),id=idFor(key),m=scan[id];if(!o||!m)return;var val=v===null?m.lo:v;if(id===0||id===9||id===18)val=Math.floor(val);try{var n=clamp(val,m.lo,m.hi)*m.scale;o.message("set",n);entryvalue(key,n);}catch(e){}}
function writeNative(key,v){var o=nativeObject(key),m=scan[idFor(key)];if(!o||!m)return false;try{o.message(m.step&&m.lo===0&&m.hi===1?"int":"float",clamp(v,m.lo,m.hi)*m.scale);return true;}catch(e){return false;}}
function baseNativeValue(key,fallback){var m=scan[idFor(key)],o=nativeObject(key);if(o)try{var v=o.getvalueof();if(Array.isArray(v)&&v.length===1)v=v[0];if(typeof v==="number"&&isFinite(v))return clamp(v/m.scale,m.lo,m.hi);}catch(e){}return fallback;}
var saveRevision=0;
function deferSave(){saveRevision++;if(!saveTask)scheduleSave(saveRevision);}
function scheduleSave(rev){saveTask=new Task(function(){saveTask=null;if(rev!==saveRevision){scheduleSave(saveRevision);return;}save();},this);saveTask.schedule(250);}
function setBankValue(bank,id,v){var prior=bank[id],d=presetDefaults[id];if(d!==undefined&&d===null&&v===null){delete bank[id];return prior!==undefined;}
 if(d!==undefined&&d!==null&&v!==null&&Math.abs(v-d)<1e-6){delete bank[id];return prior!==undefined;}
 if(prior===v||(typeof prior==="number"&&typeof v==="number"&&Math.abs(prior-v)<1e-7))return false;
 bank[id]=v;return true;
}

var velocitySettings=[],perfVoice=0,velAvailability={};
var keyboardPitch=[1,19,-1,-1,32,32,40];
/* default of the "Note" row: timbre instead of decay */
var NOTE_TARGET=[4, 3, 2, 4, 3, 3, 2];
for(var vi=0;vi<7;vi++){var decayId=[3,22,48,11,28,29,38][vi],decaySlot=0;for(var j=0;j<velocityTargets[vi].length;j++)if(velocityTargets[vi][j][1]===decayId)decaySlot=j;velocitySettings[vi]=[{target:0,amount:0},{target:decaySlot,amount:0},{target:NOTE_TARGET[vi],amount:0}];}
function hostNumber(name,fallback){
 if(!hostPatcher)return fallback;
 try{var o=hostPatcher.getnamed(name),v=o&&o.getvalueof();if(Array.isArray(v)&&v.length===1)v=v[0];if(typeof v==="number"&&isFinite(v))return v;}catch(e){}
 return fallback;
}
function readPerformanceControls(){
 for(var v=0;v<7;v++)for(var row=0;row<3;row++){
  var prefix="PERC_VM_"+v+"_"+row+"_",cfg=velocitySettings[v][row];
  velocitycfg(v,row,0,hostNumber(prefix+"Target",cfg.target));
  velocitycfg(v,row,1,hostNumber(prefix+"Amount",cfg.amount));
 }
 randomstrength(hostNumber("PERC_RandomStrength",variationStrength));
}
function showPerformance(){
 if(layoutMode||perfVoice===state.voice)return;
 for(var row=0;row<3;row++)for(var kind=0;kind<2;kind++){
  var field=kind===0?"Target":"Amount";
  outlet(7,"script","hide","PERC_VM_"+perfVoice+"_"+row+"_"+field);
  outlet(7,"script","show","PERC_VM_"+state.voice+"_"+row+"_"+field);
 }
 perfVoice=state.voice;
}
function updateVelocityAvailability(){
 if(!ready||pending||swapping)return;
 var v=state.voice;
 for(var row=0;row<3;row++){
  var d=velocityTargets[v][velocitySettings[v][row].target],p=d&&activeParam(d[1]),active=!!(p&&p.value!==null)&&!(kitMode&&row===2),key=v+"_"+row;
  if(velAvailability[key]===active)continue;
  velAvailability[key]=active;setUsable("PERC_VM_"+key+"_Amount",active);
 }
}
function velocitycfg(voice,row,kind,value){
 voice=Number(voice);row=Number(row);kind=Number(kind);value=Number(value);
 if(voice!==Math.floor(voice)||voice<0||voice>=7||row!==0&&row!==1&&row!==2||kind!==0&&kind!==1||!isFinite(value))return;
 var cfg=velocitySettings[voice][row],list=velocityTargets[voice];
 if(kind===0)cfg.target=clamp(Math.round(value),0,list.length-1);else cfg.amount=clamp(value,-100,100);
 if(kitMode||voice===state.voice)dirtyHits();
 if(voice!==state.voice)return;
 if(kind===0)updateVelocityAvailability();
}
/* effects are global: the base value is always the dial position */
var fxCommand={1000:"delay_feedback",1005:"delay_filter",1009:"delay_volume",1010:"reverb_size",1011:"reverb_damp",1019:"reverb_volume"};
function fxBase(id){var p=fxparams[id],k=p.hi===1?100:1;return clamp(hostNumber("PERC_N_"+id,fxDefaults[id]*k)/k,p.lo,p.hi);}
/* ===== values per hit =====
   The engine applies velocity, note, macros and the hat switching itself, inside the block of the note.
   This only describes what applies to each drum, and only changes are sent.
   hit <drum> <parameter> <base> <min> <max> <integer> <send> <n> {kind amount note} <n> {op value position} */
var hitIds={},hitSent=[],hitTask=null,HIT_KIND={level:2,time:3,freq:4,note:5,morph:6,send:7,fxrange:8,range:9},HIT_OP={a:0,x:1,m:2};
function hitList(voice){
 var want={},out={},id;
 if(kitMode&&isHat(voice))for(var k in scan)if(hatId(Number(k)))want[k]=[];
 var pid=keyboardPitch[voice];if(!kitMode&&pid>=0)want[pid]=[pid===1||pid===19?0:1,0,0];
 for(var row=0;row<(kitMode?2:3);row++){
  var c=velocitySettings[voice][row],d=velocityTargets[voice][c.target];if(!d||d[1]<0||c.amount===0)continue;
  want[d[1]]=(want[d[1]]||[]).concat([HIT_KIND[d[2]],c.amount,row===2?1:0]);
 }
 for(var w in want){
  id=Number(w);var fx=id>=1000,m=fx?fxparams[id]:scan[id],base=fx?fxBase(id):kitBaseValue(voice,id),mods=want[w],ops=[];
  if(base===null&&hatId(id)&&kitMode){base=scan[id].value;mods=[];}
  if(typeof base!=="number"||!isFinite(base))continue;
  if(kitMode&&!fx&&macroOps[id])for(var i=0;i<macroOps[id].length;i++){var o=macroOps[id][i],t=macroPos[o[0]]/100;if(t!==0)ops.push(HIT_OP[o[1]],o[2],t);}
  out[id]=[id,base,m.lo,m.hi,m.step&&!fx?1:0,!fx&&isSend(id)?1:0,mods.length/3].concat(mods,[ops.length/3],ops);
 }
 return out;
}
function rebuildHits(){
 if(hitTask)hitTask.cancel();hitTask=null;
 if(!ready||pending||swapping)return;
 var before=hitIds,all={};hitIds={};
 for(var v=0;v<7;v++){
  if(!kitMode&&v!==state.voice)continue;
  var list=hitList(v),sig=JSON.stringify(list);for(var id in list)hitIds[id]=true;
  if(hitSent[v]!==sig)all[v]=[list,sig];
 }
 releaseHits(before);
 for(var u in all){
  hitSent[u]=all[u][1];outlet(0,["hitbegin",Number(u)]);
  for(var k in all[u][0])outlet(0,["hit",Number(u)].concat(all[u][0][k]));
  outlet(0,["hitend",Number(u)]);
 }
}
/* parameters no hit changes any more go back to the dial value */
function releaseHits(before){
 var a=Object.keys(before).map(Number);if(before[35])a.unshift(35);
 for(var i=0;i<a.length;i++){var id=a[i];if(hitIds[id])continue;
  if(id>=1000)send(fxCommand[id],fxBase(id));
  else if(params[id]){if(params[id].value===null)send("param",id);else send("param",id,params[id].value);}
 }
}
function dirtyHits(){if(!hitTask){hitTask=new Task(rebuildHits,this);hitTask.schedule(8);}}
function clearVelocity(restore){
 if(hitTask)hitTask.cancel();hitTask=null;var before=hitIds;hitIds={};hitSent=[];
 if(!ready)return;send("hitclear");if(restore&&!pending&&!swapping)releaseHits(before);
}

var variationStrength=0,undoStack=[],UNDO_MAX=30,keepUndo=false,undoEnabled=null;
var variationSkip={8:1,17:1,21:1,35:1,43:1,45:1};
var variationTimes={2:1,3:1,6:1,10:1,11:1,14:1,22:1,23:1,24:1,28:1,29:1,38:1,39:1,48:1};
var variationFreqs={30:1,31:1,32:1,36:1,37:1,40:1};
function randomstrength(n){n=Number(n);if(isFinite(n))variationStrength=clamp(Math.round(n),0,2);}
function updateVariationUndo(){
 var enabled=undoIndex()>=0;
 if(enabled!==undoEnabled){undoEnabled=enabled;setUsable("PERC_RandomUndo",enabled);}
}
function variationValue(id,base,amount,r){
 var m=scan[id],v=base;
 if(id===1||id===19)v+=r*[2,5,12][variationStrength];
 else if(variationTimes[id])v=base>0?base*Math.pow(2,r*amount*2):Math.max(0,r*amount*(m.hi-m.lo)*.025);
 else if(variationFreqs[id])v=base*Math.pow(2,r*amount*1.6);
 else if(id===0||id===9||id===18){
  var family=Math.floor(base/11)*11;
  v=variationStrength===2?base+r*70:family+clamp(base-family+r*amount*10,0,10);
 }else v+=r*amount*(m.hi-m.lo)*.35;
 v=clamp(v,m.lo,m.hi);return m.step?Math.round(v):v;
}
function randomize(){
 if(!ready||pending||swapping)return;
 var voice=state.voice,a=soundOrder[soundGroups[voice]],old={},changed=0,strength=[.18,.45,1][variationStrength];
 for(var i=0;i<a.length;i++){
  var id=a[i],p=params[id];if(variationSkip[id]||!p||p.value===null||voice===4&&id===29||voice===5&&id===28)continue;
  var base=baseNativeValue(keyFor(id,voice),p.value),value=variationValue(id,base,strength,Math.random()*2-1);
  if(!isFinite(value)||Math.abs(value-base)<1e-7)continue;
  old[id]=exactValue(voice,id,base);changed++;edit(id,value);
 }
 if(changed){pushUndo(voice,old);if(state.group!==0)selecttab(0);}
}
/* Random All: all seven drums at once, same strength as Random Voice. Types (Model), mix and effects stay. */
function soundValue(voice,id){
 var key=keyFor(id,voice),bank=hatId(id)?state.hats[voice]:state.edits;
 if(bank.hasOwnProperty(id)&&bank[id]===null)return null;
 var v=bank.hasOwnProperty(id)?bank[id]:presetDefaults[id];
 return typeof v==="number"?baseNativeValue(key,v):null;
}
function writeSound(voice,id,v){
 if(writeNative(keyFor(id,voice),v))return;
 if(hatId(id)&&voice!==state.voice){if(setBankValue(state.hats[voice],id,v))deferSave();}
 else edit(id,v);
}
/* the dial only knows whole numbers for pitch and wave; the exact preset value is remembered here */
function exactValue(voice,id,shown){
 if(!scan[id]||!scan[id].step)return shown;
 var bank=hatId(id)&&isHat(voice)?state.hats[voice]:state.edits,v=bank.hasOwnProperty(id)?bank[id]:presetDefaults[id];
 return typeof v==="number"&&Math.abs(v-shown)<1?v:shown;
}
function restoreSound(voice,id,v){
 if(id>=1000||!scan[id]||!scan[id].step||v===Math.round(v)){writeSound(voice,id,v);return;}
 var key=keyFor(id,voice),hat=hatId(id);delete modQueue[key];
 if(setBankValue(hat?state.hats[voice]:state.edits,id,v))deferSave();
 setNative(key,v);if(hat&&voice!==state.voice||!params[id])return;
 params[id].value=v;lastSent[id]=v;send("param",id,v);noteModulation(id);
}
function randomizeall(){
 if(!ready||pending||swapping)return;
 var all={},changed=0,strength=[.18,.45,1][variationStrength];
 for(var voice=0;voice<7;voice++){
  var a=soundOrder[soundGroups[voice]],old={};all[voice]=old;
  for(var i=0;i<a.length;i++){
   var id=a[i];if(variationSkip[id]||voice===4&&id===29||voice===5&&id===28)continue;
   var base=soundValue(voice,id);if(base===null)continue;
   var value=variationValue(id,base,strength,Math.random()*2-1);
   if(!isFinite(value)||Math.abs(value-base)<1e-7)continue;
   old[id]=exactValue(voice,id,base);changed++;writeSound(voice,id,value);
  }
 }
 if(changed)pushUndo(-1,all);
}
/* Undo for Random All. A drum that was changed on its own afterwards stays as it is,
   and its own undo then leads all the way back. */
function undoAll(all,from){
 for(var voice=0;voice<7;voice++){
  var later=null;for(var i=from;i<undoStack.length&&!later;i++)if(undoStack[i].kit===playKit()&&(undoStack[i].voice===voice||undoStack[i].voice===-1))later=undoStack[i];
  var target=later?(later.voice===-1?later.values[voice]:later.values):null;
  for(var id in all[voice]){if(target)target[id]=all[voice][id];else restoreSound(voice,Number(id),all[voice][id]);}
 }
}
function undoIndex(){for(var i=undoStack.length-1;i>=0;i--)if((undoStack[i].voice===state.voice||undoStack[i].voice===-1)&&undoStack[i].kit===playKit())return i;return -1;}
function pushUndo(voice,values){undoStack.push({voice:voice,kit:playKit(),values:values});if(undoStack.length>UNDO_MAX)undoStack.shift();updateVariationUndo();}
function undoVariation(){
 if(!ready||pending||swapping)return;var i=undoIndex();if(i<0)return;
 var entry=undoStack.splice(i,1)[0],a=entry.values;
 if(entry.voice===-1){undoAll(a,i);updateVariationUndo();return;}
 for(var id in a)if(a.hasOwnProperty(id)){if(a[id]===null)off(Number(id));else restoreSound(state.voice,Number(id),a[id]);}
 updateVariationUndo();
}
var modQueue={},modTask=null,lastSent={},uiTask=null;
var MOD_INTERVAL=10,lastFlush=-1000;
var namedSwitch={35:1,43:1};
function nativeedit(key,hostValue){
 key=Number(key);var id=idFor(key),m=scan[id];hostValue=Number(hostValue);
 if(!m||!params[id]||!ready||swapping||pending||!isFinite(hostValue))return;
 modQueue[key]=hostValue;
 if(!modTask){modTask=new Task(flushNative,this);modTask.schedule(Math.max(0,MOD_INTERVAL-(Date.now()-lastFlush)));}
}
function flushNative(){
 modTask=null;lastFlush=Date.now();var batch=modQueue;modQueue={};if(!ready||pending||swapping)return;
 for(var key in batch)if(batch.hasOwnProperty(key))applyNative(Number(key),batch[key]);
}
function applyNative(key,hostValue){
 var id=idFor(key),m=scan[id],p=params[id];if(!m||!p)return;
 var bucket=hatId(id)?(key>=200?5:4):0,bank=bucket?state.hats[bucket]:state.edits;
 var v=clamp(hostValue/m.scale,p.lo,p.hi);if(m.step)v=Math.round(v);entryvalue(key,v*m.scale);

 var b=baseNativeValue(key,v);b=clamp(b,p.lo,p.hi);if(m.step)b=Math.round(b);
 if(setBankValue(bank,id,b)){deferSave();if(id===45&&voiceBase===2)requestRename();}
 if(bucket&&state.voice!==bucket)return;
 var previous=lastSent.hasOwnProperty(id)?lastSent[id]:p.value;
 if(previous!==null&&Math.abs(v-previous)<1e-7)return;
 p.value=v;lastSent[id]=v;send("param",id,v);

 noteModulation(id);
}
function noteModulation(id){
 if(id===45||(namedSwitch[id]&&ids().indexOf(id)>=0))requestUI();
 for(var row=0;row<3;row++)if(velAvailability[state.voice+"_"+row]===false&&velocityTargets[state.voice][velocitySettings[state.voice][row].target][1]===id)requestUI();
}
function requestUI(){
 if(uiTask)return;
 uiTask=new Task(function(){uiTask=null;publishUI();},this);uiTask.schedule(40);
}
function clearModulation(){
 if(modTask)modTask.cancel();modTask=null;modQueue={};lastSent={};lastFlush=-1000;
 if(uiTask)uiTask.cancel();uiTask=null;
 if(entryTask)entryTask.cancel();entryTask=null;entryPending={};
}
function syncNative(){
 for(var k in scan){var id=Number(k),p=params[id];if(!p)continue;
  if(hatId(id)){for(var b=4;b<=5;b++){var bank=state.hats[b],v=bank.hasOwnProperty(id)?bank[id]:presetDefaults[id];if(v!==undefined)setNative(keyFor(id,b),v);else if(state.voice===b)setNative(keyFor(id,b),p.value);}}
  else setNative(id,p.value);
 }
}
function layout(){
 if(layoutMode)return;
 var a=ids(),signature=state.voice+":"+state.group+":"+a.join(",");
 if(signature===layoutSignature)return;layoutSignature=signature;cancelentry();
 var next={};for(var i=0;i<a.length;i++)next[keyFor(a[i],state.voice)]=true;
 for(var k in visibleNative)if(!next[k])showControl(k,false);
 for(var k in next)showControl(k,true);
 visibleNative=next;
}
function showControl(key,on){
 key=Number(key);var id=idFor(key),cmd=on?"show":"hide";
 outlet(7,"script",cmd,"PERC_N_"+key);
 showEntry(key,on);
 var sw=key===35||key===235||key===43||key===1002||key===1003;
 if(sw)outlet(7,"script",cmd,"PERC_Label_"+key);
}
var uiCache={},uiPage=-1,lastSelected=null,iconModel=-1;
/* The Perc icon shows the type that really sounds: base value + macros + velocity.
   Factory presets: [macro, strength] on the Perc type; without an entry macro 1 with strength 1 applies. */
var percMap={"Bit Glitch":[[0,0.9]],"Crunchy":[[0,-1.0],[2,1.1]],"Crushed Kit":[[0,-1.0]],"Decay Refusal":[[0,-1.02]],"DiscoBiscuits":[[0,2.0]],"Drive Pig":[[0,2.0]],"Drum and Bleep":[[0,-0.8]],"Electroshock":[[0,-2.0]],"FMild":[[0,0.72]],"Good Old Days":[[0,-1.0]],"Heavy Dirty":[],"Hi Mum":[[0,1.11]],"KickSatur8":[[2,0.69],[3,-1.0]],"Neuron Misfire":[[0,-0.8]],"Really Like":[[0,2.0]],"Remote Viewer":[[0,2.0]],"Rowlands Rat":[[3,-2.0]],"SIiplified":[],"ScoopyMids":[[0,0.5]],"Sharp Sticks":[[0,-1.0]],"Speed Up":[[0,-0.9]],"Spite Caverm":[[0,2.0]],"Techstep":[[0,2.0]],"Tensoon":[[0,2.0]],"Tuned909":[[0,-0.91]],"Waverunner":[[0,-2.0]],"Witch Please":[[0,2.0]]};
function percType(){
 var base=typeof engineOut[45]==="number"?engineOut[45]:params[45]?params[45].value:0,name=kits[playKit()];
 if(typeof base!=="number")base=0;
 if(kitMode&&!ownMacros[name]){var map=percMap.hasOwnProperty(name)?percMap[name]:[[0,1]];for(var i=0;i<map.length;i++)base+=(macroSent[map[i][0]]||0)*map[i][1]*.04;}
 return Math.floor(clamp(base,0,4)+.5);
}
/* if the sounding type differs from the dial, the icon shows an M and the heading above "Model" names the type */
var PERC_TYPES=["Clap","Clap+","Maracas","Shaker","Cowbell"],PERC_HEAD="PERC_Title_0_2_Source",percMacro=-1,percHead="Source";
function updatePercIcon(){
 var pm=percType(),base=params[45]?params[45].value:null,on=kitMode&&typeof base==="number"&&pm!==Math.round(base)?1:0,head=on?"M: "+PERC_TYPES[pm]:"Source";
 if(pm!==iconModel){iconModel=pm;outlet(4,"percmodel",pm);}
 if(on!==percMacro){percMacro=on;outlet(4,"percmacro",on);}
 if(head!==percHead){
  percHead=head;outlet(7,"script","send",PERC_HEAD,"set",head);
  var c=null;try{c=max.getcolor(on?"live_value_arc":"live_control_fg");}catch(e){}
  if(c&&c.length>=4)outlet(7,"script","send",PERC_HEAD,"textcolor",c[0],c[1],c[2],c[3]);
 }
}
function publishUI(){
 showPerformance();showTabs();showTitles();showSync();updateVariationUndo();updateVelocityAvailability();

 updatePercIcon();

 if(!layoutMode&&uiPage!==state.group){
  uiPage=state.group;uiCache={};if(uiPage<3)outlet(6,"page",uiPage);outlet(7,"script","send","PERC_TabKit","set",uiPage);outlet(7,"script",uiPage===1?"show":"hide","PERC_Gain");showEntry("gain",uiPage===1);
  for(var page=0;page<3;page++){
   if(page>0){for(var row=0;row<2;row++)outlet(7,"script",page===uiPage?"show":"hide","PERC_Section_"+page+"_"+row);}
  }
 }
 if(state.group===2&&syncLabel&&uiCache.syncLabel!==syncLabel){uiCache.syncLabel=syncLabel;outlet(7,"script","send","PERC_Section_2_0","set",syncLabel);}

}
function selecttab(i){i=Number(i);if(!(i>=0&&i<=(kitMode?3:2))||i!==Math.floor(i))return;cancelentry();state.group=i;drag=null;hover=null;lastSelected=null;save();redraw();}
function syncVoice(setMenu){outlet(3,"voice",state.voice);if(ready)send("route_voice",state.voice);outlet(4,setMenu===false?"activevoice":"set",state.voice);}
var liveHostReady=false,renameTask=null,lastAppliedName="";
function hostready(){liveHostReady=true;layoutcheck();readPerformanceControls();requestRename();}
function desiredName(){
 var type=voices[voiceBase];
 if(voiceBase===2){
  var models=["Clap","Clap+","Maracas","Shaker","Cowbell"];
  var model=state.edits.hasOwnProperty(45)?state.edits[45]:presetDefaults[45];
  if(typeof model==="number"&&isFinite(model))type=models[clamp(Math.round(model),0,4)];
 }
 return (kitMode?"Kit":type)+" - "+kits[state.kit];
}
function requestRename(){
 if(!liveHostReady||!ready||pending||swapping||modKit!==null||typeof LiveAPI==="undefined")return;
 var name=desiredName();
 if(renameTask){renameTask.cancel();renameTask=null;}
 if(name===lastAppliedName)return;
 renameTries=0;var t=Date.now(),busy=t-lastRename<4000;lastRename=t;
 renameTask=new Task(applyName,this);renameTask.schedule(busy?4000:150);
}
/* Live objects: find the id first, then open exactly that object and check it before every access.
   If Live is not ready yet or the device is being deleted, try again later without a message. */
var renameTries=0;
function liveId(path){var a=new LiveAPI(function(){},path);return a?Number(a.id)||0:0;}
function liveValid(a){return !!a&&Number(a.id)>0&&String(a.path===undefined||a.path===null?"":a.path).replace(/["\s]/g,"")!=="";}
function liveOpen(id){if(!id)return null;var a=new LiveAPI(function(){},"id "+id);return liveValid(a)&&Number(a.id)===id?a:null;}
function liveName(a){if(!liveValid(a))return null;var v=a.get("name");return v===null||v===undefined?null:Array.isArray(v)?v.join(" "):String(v);}
function findTrack(){
 var path="this_device";
 for(var depth=0;depth<16;depth++){
  path+=" canonical_parent";var a=liveOpen(liveId(path));if(!a)return null;
  if(String(a.type)==="Track")return a;
 }
 return null;
}
function renameLater(){if(renameTries++<8&&!renameTask){renameTask=new Task(applyName,this);renameTask.schedule(500);}}
function applyName(){
 renameTask=null;if(!liveHostReady||!ready||pending||swapping||modKit!==null)return;
 var name=desiredName();if(name===lastAppliedName)return;
 try{
  var device=liveOpen(liveId("this_device")),track=device?findTrack():null;
  var now=liveName(device),trackNow=liveName(track);
  if(now===null||trackNow===null){renameLater();return;}
  if(now!==name&&liveValid(device))device.set("name",name);
  /* Live itself replaces a leading "#" with the track number and keeps it up to date when the track moves */
  if((!/^(#+|\d+) /.test(trackNow)||trackNow.replace(/^(#+|\d+) /,"")!==name)&&liveValid(track))track.set("name","# "+name);
  lastAppliedName=name;renameTries=0;
 }catch(e){renameLater();}
}
var voiceOff=0,voiceTask=null;
function voiceTarget(){return clamp(voiceBase+voiceOff,0,6);}
function voiceedit(n){
 n=Math.round(Number(n));if(!isFinite(n)||n<0||n>=7)return;
 if(n!==voiceBase){voiceBase=n;deferSave();requestRename();}
 changeVoice(voiceTarget(),false);
}
function selectvoice(n){
 n=Number(n);if(n!==Math.floor(n)||n<0||n>=7)return;voiceBase=n;
 outlet(4,"set",n);changeVoice(voiceTarget(),false);syncVoice(false);requestRename();save();
}
function changeVoice(n,manual){
 if(n===state.voice){if(manual)syncVoice(true);return;}
 cancelentry();clearVelocity(true);if(!kitMode)killpads();state.voice=n;lastSelected=null;hover=null;drag=null;syncVoice(manual);
 if(ready&&isHat(n)&&!pending&&Object.keys(presetDefaults).length===84)activateHat(n);
 rebuildHits();
 redraw();
}
function activateHat(n){
 if(loadedHat===n)return;
 var bank=state.hats[n];
 for(var k in scan){var id=Number(k);if(!hatId(id))continue;var v=bank.hasOwnProperty(id)?bank[id]:presetDefaults[id];if(v===undefined)continue;
  if(v===null)send("param",id);else send("param",id,v);
  if(!swapping&&params[id])params[id].value=v;lastSent[id]=v;
 }
 loadedHat=n;if(swapping)scheduleRefresh();else {requestUI();}
}
function preview(){audition(kitMode?KIT_NOTE[state.voice]:60);}
var params={}, kitLabel="", ready=false, status="", drag=null, hits=[], held={},tasks={}, refreshTask=null, restoreTask=null, applyTask=null, pending=false, hover=null;
var W=310,H=166,scale=1,ox=0,oy=0;

var C={};
function themeColor(id,fallback){try{var v=max.getcolor(id);if(v&&v.length>=4&&v[3]>0&&isFinite(v[0])&&isFinite(v[1])&&isFinite(v[2]))return [v[0],v[1],v[2],v[3]];}catch(e){}return fallback;}
function blend(a,b,t){return [a[0]+(b[0]-a[0])*t,a[1]+(b[1]-a[1])*t,a[2]+(b[2]-a[2])*t,1];}
function luminance(c){return c[0]*.2126+c[1]*.7152+c[2]*.0722;}
function ink(c){return luminance(c)>.53?[.10,.10,.10,1]:[.93,.93,.93,1];}
function theme(){
 var bg=themeColor("live_surface_bg",themeColor("live_lcd_bg",[.22,.22,.22,1]));
 var text=themeColor("live_control_fg",ink(bg));
 if(Math.abs(luminance(text)-luminance(bg))<.32)text=ink(bg);
 var card=themeColor("live_control_bg",blend(bg,text,.08));
 var accent=themeColor("live_value_arc",themeColor("live_control_fg_on",text));
 if(Math.abs(luminance(accent)-luminance(bg))<.18)accent=text;
 C={bg:bg,card:card,selected:blend(bg,text,.13),track:blend(bg,text,.24),text:text,sub:blend(bg,text,.65),cyan:accent,magenta:themeColor("live_control_fg_on",accent),key:blend(bg,text,.12)};
}
var lastDump=0, staged={}, commitTask=null, fallbackTask=null, swapping=false, collecting=false;

function commitParams(){
 var wasSwapping=swapping;commitTask=null;if(fallbackTask)fallbackTask.cancel();fallbackTask=null;
 if(swapping && !collecting)return;
 var needsUI=wasSwapping;
 for(var id in staged)if(staged.hasOwnProperty(id)){if(!wasSwapping&&hitIds[id])continue;if((namedSwitch[id]||Number(id)===45)&&(!params[id]||params[id].display!==staged[id].display||params[id].value!==staged[id].value))needsUI=true;params[id]=staged[id];}
 staged={};swapping=false;collecting=false;
 if(wasSwapping){syncNative();requestRename();rebuildHits();send("playready");}else updateVelocityAvailability();
 if(Object.keys(params).length)status="";
 if(needsUI)redraw();
}
function queueCommit(){
 if(swapping && (!collecting||Object.keys(staged).length<84))return;
 if(commitTask)return;
 commitTask=new Task(commitParams,this);commitTask.schedule(35);
}

function clamp(x,a,b){return Math.max(a,Math.min(b,x));}
function redraw(){layout();publishUI();mgraphics.redraw();}
function save(){try{notifyclients();}catch(e){}}
/* Above 50 % the internal send bus of the engine overflows (crackle).
   The dial 0..100 % is therefore mapped smoothly to 0..50 %; small values stay almost the same. */
var timbreSent=null;
function isSend(id){return id>=51&&id<=77&&((id-51)%5===0||(id-52)%5===0);}
function sendToEngine(v){return v/(1+v);}
function sendFromEngine(e){e=Math.min(.5,Math.max(0,e));return e/(1-e);}
var engineVal={};
function send(){
 var a=arguments;
 if(a[0]==="param"){
  if(a.length===3){engineVal[a[1]]=Number(a[2]);var mv=macroApply(Number(a[1]),Number(a[2]));engineOut[a[1]]=mv;a=["param",a[1],mv];}
  else{engineVal[a[1]]=null;delete engineOut[a[1]];}
 }
 if(a[0]==="param"&&hitIds[a[1]]&&!pending&&!swapping){if(Number(a[1])===34&&a.length===3)timbreSent=engineVal[34];dirtyHits();return;}
 if(a.length===3&&a[0]==="param"&&isSend(Number(a[1]))){outlet(0,"param",a[1],sendToEngine(Number(a[2])));return;}
 if(a.length===2&&a[0]==="delay_filter"){outlet(0,"delay_filter",Math.min(11000,Number(a[1])));return;}
 sendRaw.apply(this,a);
 if(a[0]==="param"&&Number(a[1])===45&&ready&&!pending&&!swapping)updatePercIcon();
 /* a model change of the hats resets their timbre in the engine */
 if(a.length===3&&a[0]==="param"&&Number(a[1])===35&&timbreSent!==null){engineOut[34]=macroApply(34,timbreSent);sendRaw("param",34,engineOut[34]);if(hitIds[34])dirtyHits();}
 if(a.length===3&&a[0]==="param"&&Number(a[1])===34)timbreSent=engineVal[34];
}
function sendRaw(){if(arguments.length===1)outlet(0,arguments[0]);else if(arguments.length===2)outlet(0,arguments[0],arguments[1]);else if(arguments.length===3)outlet(0,arguments[0],arguments[1],arguments[2]);}
function midi(s,n,v){outlet(1,"raw",s,n,v);}
function killpads(){for(var n in tasks){tasks[n].cancel();}tasks={};for(var k in held)midi(128,Number(k),0);held={};}
function panic(){clearVelocity(true);killpads();outlet(3,"clear");send("route_clear");send("panic");dirtyHits();redraw();}

function refresh(){lastDump=Date.now();if(swapping){if(pending)return;collecting=true;staged={};if(fallbackTask)fallbackTask.cancel();fallbackTask=new Task(commitParams,this);fallbackTask.schedule(400);}
 send("dump");}
function scheduleRefresh(){if(refreshTask)refreshTask.cancel();refreshTask=new Task(function(){refreshTask=null;refresh();},this);refreshTask.schedule(120);}
function applyBank(bank){for(var id in bank)if(bank.hasOwnProperty(id)){var v=bank[id];if(v===null)send("param",Number(id));else send("param",Number(id),v);}}
function loadPresetBase(){
 var k=playKit();if(k===initKit||ownKit(k))send("init");else send("preset",kits[k]);
}
function finishBase(){
 if(!capturingBase||!pending)return;capturingBase=false;if(baseTask)baseTask.cancel();baseTask=null;
 presetDefaults=baseStage;baseStage={};pending=false;timbreSent=typeof presetDefaults[34]==="number"?presetDefaults[34]:null;
 buildMacros();

 var delaySends=[51,56,61,66,71,76];
 for(var i=0;i<delaySends.length;i++){var id=delaySends[i];var v=presetDefaults[id];
 if(typeof v==="number"&&isFinite(v)){var reduced=playKit()===initKit?0:Math.min(.15,Math.abs(v-.5)<.000001?.05:v);presetDefaults[id]=reduced;send("param",id,reduced);}}
 var reverbSends=[52,57,62,67,72,77];
 for(var j=0;j<reverbSends.length;j++){var rid=reverbSends[j],v=presetDefaults[rid];if(typeof v==="number"&&isFinite(v)){presetDefaults[rid]=playKit()===initKit?0:v/10;send("param",rid,presetDefaults[rid]);}}
 var own=ownKit(playKit());if(own){send("param",35,own[35]);for(var n=0;n<own.length;n++){presetDefaults[n]=own[n];if(n!==35)send("param",n,own[n]);}}
 applyBank(state.edits);loadedHat=null;if(isHat(state.voice)){applyBank(state.hats[state.voice]);loadedHat=state.voice;}applyMacros();scheduleRefresh();redraw();
}
function applyEdits(){if(!pending||capturingBase)return;capturingBase=true;baseStage={};
 baseTask=new Task(finishBase,this);baseTask.schedule(350);send("dump");
}
function restore(){if(!ready)return;clearVelocity(false);if(!keepUndo)undoStack=[];keepUndo=false;clearModulation();if(saveTask)saveTask.cancel();saveTask=null;cancelentry();if(baseTask)baseTask.cancel();baseTask=null;capturingBase=false;baseStage={};presetDefaults={};loadedHat=null;panic();engineVal={};engineOut={};macroOps={};macroSent=[];if(applyTask)applyTask.cancel();if(refreshTask)refreshTask.cancel();if(commitTask)commitTask.cancel();commitTask=null;if(fallbackTask)fallbackTask.cancel();fallbackTask=null;staged={};swapping=true;collecting=false;hover=null;drag=null;kitLabel="";if(!Object.keys(params).length)status="";outlet(2,"set",state.kit);state.voice=voiceTarget();syncVoice(false);pending=true;applyTask=new Task(applyEdits,this);applyTask.schedule(350);loadPresetBase();redraw();}
function start(){if(ready)return;ready=true;send("route_mode",kitMode?1:0);send("route_voice",state.voice);playmode(hostNumber("PERC_Mode",kitMode?1:0));if(state.group===3&&!kitMode)state.group=0;for(var mk=0;mk<8;mk++)macroPos[mk]=clamp(hostNumber("PERC_Page_3_a_M"+(mk+1),0),0,100);readPerformanceControls();kitBase=state.kit;voiceOff=Math.round(hostNumber("PERC_VoiceMod",0));kitOff=Math.round(hostNumber("PERC_PresetMod",0));restore();kitLater(60);}
function selectpreset(n){n=Number(n);if(n!==Math.floor(n)||n<0||n>=kits.length)return;if(state.kit===n&&ready&&kitLabel)return;state.kit=n;state.edits={};state.hats={4:{},5:{}};if(ready)restore();save();}
function presetname(){kitLabel=Array.prototype.slice.call(arguments).join(" ");status="";if(pending&&!capturingBase){if(applyTask)applyTask.cancel();applyTask=new Task(applyEdits,this);applyTask.schedule(20);}redraw();}

function error(){status="Engine: "+Array.prototype.slice.call(arguments).join(" ");redraw();}
function param(id,name,value,lo,hi){
 id=Number(id);lo=Number(lo);hi=Number(hi);
 if(id<0||id>4095||id!==Math.floor(id)||!isFinite(lo)||!isFinite(hi)||hi<lo)return;
 var off=String(value)==="off",v=off?null:Number(value);if(!off&&!isFinite(v))return;
 if(!capturingBase&&v!==null&&isSend(id))v=sendFromEngine(v);
 /* macros only sit on top: the base value is what is shown and saved */
 if(!capturingBase&&v!==null&&kitMode&&macroOps[id]&&typeof engineVal[id]==="number")v=engineVal[id];
 var display=Array.prototype.slice.call(arguments,5).join(" ");
 var old=staged[id]||params[id];
 if(capturingBase){if(id<=83)baseStage[id]=v;
  if(Object.keys(baseStage).length===84){if(baseTask)baseTask.cancel();baseTask=new Task(finishBase,this);baseTask.schedule(1);}return;
 }
 if(!swapping){
  if(hitIds[id])return; /* belongs to the hit, not to the dial */
 }
 var note=/^[A-Ga-g](?:[#♯b♭-])?-?\d+(?:\s|$|[+-])/.test(display);
 var discrete=note||(/(?:^|[ /_-])(?:model|mode|type|routing|route|output|destination)(?:$|[ /_-])/i.test(String(name))&&Math.floor(lo)===lo&&Math.floor(hi)===hi);
 staged[id]={id:id,name:String(name),value:v,lo:lo,hi:hi,display:display||(old?old.display:(off?"off":"…")),step:(scan[id]&&scan[id].step)||discrete?1:0};
 queueCommit();
}

function getvalueof(){
 var a=[7,state.kit,voiceBase,state.group];
 function append(bucket,bank){var ids=Object.keys(bank).sort(function(a,b){return Number(a)-Number(b);});for(var i=0;i<ids.length;i++){var id=Number(ids[i]),v=bank[id];a.push(bucket,id,v===null?0:1,v===null?0:v);}}
 var own=modBank||state;append(0,own.edits);append(4,own.hats[4]);append(5,own.hats[5]);
 return a;
}
function validKit(k){return k===Math.floor(k)&&k>=0&&k<kits.length;}
function validEdit(id,v){return id===Math.floor(id)&&id>=0&&id<=83&&(v===null||(typeof v==="number"&&isFinite(v)));}
function oldGroup(n){return n===0?0:n<=2?1:2;}
function setvalueof(){
 try{
  var args=Array.prototype.slice.call(arguments),a=args.length===1&&Array.isArray(args[0])?args[0]:args,p=newState();
  if(a.length===1&&typeof a[0]==="string"&&a[0].charAt(0)==="{"){
   var old=JSON.parse(a[0]);if(old.v!==2||!validKit(old.kit))throw Error("Invalid legacy PERC state");
   p.kit=kitFromOld(old.kit,2);p.voice=clamp(Number(old.voice)||0,0,6)|0;p.group=oldGroup(clamp(Number(old.group)||0,0,4)|0);

   for(var k in old.edits){var id=Number(k),v=old.edits[k];if(validEdit(id,v)){if(hatId(id)){p.hats[4][id]=v;p.hats[5][id]=v;}else p.edits[id]=v;}}
  }else{
   if(a.length<4||(Number(a[0])!==3&&Number(a[0])!==4&&Number(a[0])!==5&&Number(a[0])!==6&&Number(a[0])!==7)||(a.length-4)%4!==0||(!validKit(Number(a[1]))&&!(Number(a[0])===5&&Number(a[1])===53)))throw Error("Invalid PERC state");
   p.kit=Number(a[0])===7?Number(a[1]):kitFromOld(Number(a[1]),Number(a[0]));p.voice=clamp(Number(a[2])||0,0,6)|0;p.group=Number(a[0])===3?oldGroup(clamp(Number(a[3])||0,0,4)|0):(clamp(Number(a[3])||0,0,3)|0);
   
   for(var i=4;i<a.length;i+=4){var bucket=Number(a[i]),id=Number(a[i+1]),flag=Number(a[i+2]),v=flag===0?null:Number(a[i+3]);
    if(bucket===9)continue;if((flag!==0&&flag!==1)||!validEdit(id,v))continue;if(bucket===0&&!hatId(id))p.edits[id]=v;else if(isHat(bucket)&&hatId(id))p.hats[bucket][id]=v;}

  }
  clearVelocity(false);undoStack=[];kitMemory={};modKit=null;modBank=null;clearModulation();if(saveTask)saveTask.cancel();saveTask=null;state=p;voiceBase=p.voice;kitBase=p.kit;syncVoice();if(ready){kitLater(60);swapping=true;pending=true;if(restoreTask)restoreTask.cancel();restoreTask=new Task(restore,this);restoreTask.schedule(50);}redraw();
 }catch(e){status="Unable to restore state";redraw();}
}
function ids(){
 if(state.group===3)return [];
 if(state.group===2)return fxOrder.slice();
 if(state.group===0){var a=soundOrder[soundGroups[state.voice]].slice();return a.filter(function(id){return !(state.voice===4&&id===29||state.voice===5&&id===28);});}
 var lo=49+mixIndex[state.voice]*5,a=[];for(var id=lo;id<lo+5;id++)a.push(id);
 for(var id=79;id<=83;id++)a.push(id);return a;
}
function edit(id,value){if(id>=1000){fxedit(id,value);return;}if(swapping)return;var p=params[id];if(!p)return;value=Number(value);if(!isFinite(value))return;if(p.step)value=Math.round(value/p.step)*p.step;value=clamp(value,p.lo,p.hi);
 if(writeNative(keyFor(id,state.voice),value))return;
 if(value===p.value)return;if(setBankValue(bankFor(id),id,value)){deferSave();if(id===45&&voiceBase===2)requestRename();}p.value=value;lastSent[id]=value;send("param",id,value);noteModulation(id);
}
function resetparam(id){
 id=Number(id);cancelentry();if(id>=1000){fxedit(id,fxDefaults[id]);return;}
 if(swapping||!presetDefaults.hasOwnProperty(id))return;var v=presetDefaults[id];
 if(v===null){off(id);delete bankFor(id)[id];save();return;}restoreSound(state.voice,id,v);delete bankFor(id)[id];save();
}
function cancelentry(){entryId=null;}

function off(id){if(id>=1000)return;if(swapping||!params[id])return;delete modQueue[keyFor(id,state.voice)];bankFor(id)[id]=null;params[id].value=null;lastSent[id]=null;setNative(keyFor(id,state.voice),null);send("param",id);if(id===45&&voiceBase===2)requestRename();scheduleRefresh();save();redraw();}
function audition(n){if(tasks[n])tasks[n].cancel();if(held[n])midi(128,n,0);held[n]=1;midi(144,n,108);var t=new Task(function(){midi(128,n,0);delete held[n];delete tasks[n];redraw();},this);tasks[n]=t;t.schedule(135);redraw();}
function color(c){mgraphics.set_source_rgba(c[0],c[1],c[2],c[3]);}
function rect(x,y,w,h,c){if(w<=0||h<=0)return;color(c);mgraphics.rectangle(ox+x*scale,oy+y*scale,w*scale,h*scale);mgraphics.fill();}
function txt(s,x,y,size,c,bold){color(c);mgraphics.select_font_face(bold?"Arial Bold":"Arial");mgraphics.set_font_size(size*scale);mgraphics.move_to(ox+x*scale,oy+y*scale);mgraphics.show_text(String(s));}
function widthOf(s,size,bold){mgraphics.select_font_face(bold?"Arial Bold":"Arial");mgraphics.set_font_size(size*scale);try{var m=mgraphics.text_measure(String(s));if(m&&m[0]>0)return m[0]/scale;}catch(e){}return String(s).length*size*.53;}
function fit(s,w,size){s=String(s);if(widthOf(s,size,false)<=w)return s;while(s.length>1&&widthOf(s+"…",size,false)>w)s=s.substr(0,s.length-1);return s+"…";}
function center(s,x,y,w,size,c,bold){var sw=widthOf(s,size,bold);txt(s,x+(w-sw)/2,y,size,c,bold);}
function pathArc(cx,cy,r,a,b,c,width){color(c);mgraphics.set_line_width(width*scale);mgraphics.arc(ox+cx*scale,oy+cy*scale,r*scale,a,b);mgraphics.stroke();}
function line(x1,y1,x2,y2,c,w){color(c);mgraphics.set_line_width(w*scale);mgraphics.move_to(ox+x1*scale,oy+y1*scale);mgraphics.line_to(ox+x2*scale,oy+y2*scale);mgraphics.stroke();}
function hit(x,y,w,h,fn,kind,id){hits.push({x:x,y:y,w:w,h:h,fn:fn,kind:kind,id:id});}
function tab(x,y,w,h,t,active,fn){if(active){rect(x,y,w,h,C.selected);rect(x,y+h-1,w,1,C.cyan);}center(t,x,y+h*.68,w,11,active?C.cyan:C.text,false);hit(x,y,w,h,fn);}
function roundrect(x,y,w,h,r,c){color(c);mgraphics.rectangle_rounded(ox+x*scale,oy+y*scale,w*scale,h*scale,r*scale,r*scale);mgraphics.fill();}
function paint(){
 theme();var r=box.rect;scale=Math.min((r[2]-r[0])/W,(r[3]-r[1])/H);if(!(scale>0))scale=1;ox=((r[2]-r[0])-W*scale)/2;oy=((r[3]-r[1])-H*scale)/2;hits=[];
 rect(0,0,W,H,C.bg);
 rect(3,3,W-6,23,C.card);
 var tabs=["Sound","Mix","Delay / Reverb"];
 for(var i=0;i<3;i++)(function(i){
   var x=5+i*100;
   if(state.group===i){rect(x,5,98,19,C.selected);rect(x,23,98,1,C.cyan);}
   center(tabs[i],x,18,98,11,state.group===i?C.cyan:C.sub,state.group===i);
   hit(x,5,98,19,function(){selecttab(i);});
 })(i);
 var a=ids();
 for(i=0;i<a.length&&i<10;i++){
    var p=activeParam(a[i]),x=3+(i%5)*61,top=29+Math.floor(i/5)*56,cx=x+30,cy=top+26;
    if(!p)continue;
    var active=(hover===p.id)||(drag&&drag.id===p.id);

    if(active)roundrect(x+1,top,59,54,4,C.selected);
    else if(i%5!==0)line(x,top+7,x,top+48,blend(C.bg,C.track,.45),.65);
    center(fit(p.name,58,10),x,top+9,60,10,C.text,false);
    var nativeShown=!!visibleNative[keyFor(p.id,state.voice)];
    if(!nativeShown){var f=p.value===null?0:paramFraction(p,p.value),start=Math.PI*.75,end=Math.PI*2.25;
    pathArc(cx,cy,12.5,start,end,C.track,2.4);
    if(f>0)pathArc(cx,cy,12.5,start,start+(end-start)*f,C.cyan,2.4);
    var ang=start+(end-start)*f;line(cx,cy,cx+Math.cos(ang)*9.5,cy+Math.sin(ang)*9.5,C.text,1.3);}
    center(fit(p.display,58,10),x,cy+23,60,10,active?C.cyan:C.sub,false);
    hit(x,top,60,54,null,"param",p.id);
    hit(x,top,60,11,null,"label",p.id);
    hit(x,top+40,60,14,null,"value",p.id);
 }
 var hp=hover===null?null:activeParam(hover);
 line(4,143,W-4,143,C.track,.65);
 if(hp)txt(fit(hp.name+"  "+hp.display,300,10),5,157,10,C.text,false);
 else if(status)txt(fit(status,300,10),5,157,10,C.sub,false);
 else txt("Value: type   ·   Name: double-click reset",5,157,10,C.sub,false);
}
function paramFraction(p,v){if(p.id===1005)return clamp(Math.log(clamp(v,p.lo,p.hi)/p.lo)/Math.log(p.hi/p.lo),0,1);return clamp((v-p.lo)/(p.hi-p.lo||1),0,1);}
function dragValue(p,start,d,shift){
 if(p.id===1005)return p.lo*Math.pow(p.hi/p.lo,clamp(paramFraction(p,start)+d/(shift?1000:100),0,1));
 if(p.step===1&&(p.id<1000||p.hi-p.lo<=40))return Math.round(start)+Math.round(d/(shift?18:6));
 return start+d*(p.hi-p.lo)/(shift?1000:100);
}
function onclick(x,y,but,cmd,shift,capslock,option,ctrl){x=(x-ox)/scale;y=(y-oy)/scale;drag=null;for(var i=hits.length-1;i>=0;i--){var h=hits[i];if(x>=h.x&&x<h.x+h.w&&y>=h.y&&y<h.y+h.h){if(h.kind==="value"){if(option){off(h.id);return;}return;}if(h.kind==="label"){cancelentry();if(option)off(h.id);return;}if(h.kind==="param"){var p=activeParam(h.id);if(option){off(h.id);return;}drag={id:h.id,startY:y,startX:x,start:p.value===null?p.lo:p.value};}else if(h.fn)h.fn();return;}}}
function ondblclick(x,y){x=(x-ox)/scale;y=(y-oy)/scale;for(var i=hits.length-1;i>=0;i--){var h=hits[i];if((h.kind==="label"||h.kind==="param")&&x>=h.x&&x<h.x+h.w&&y>=h.y&&y<h.y+h.h){resetparam(h.id);return;}}}
function ondrag(x,y,but,cmd,shift){if(!drag)return;if(!but){drag=null;save();scheduleRefresh();return;}x=(x-ox)/scale;y=(y-oy)/scale;var p=activeParam(drag.id);if(p){var d=(drag.startY-y)+(x-drag.startX)*.35;var value=dragValue(p,drag.start,d,shift);edit(p.id,value);}}
function onidle(x,y){x=(x-ox)/scale;y=(y-oy)/scale;var found=null;for(var i=0;i<hits.length;i++){var h=hits[i];if(h.kind==="param"&&x>=h.x&&x<h.x+h.w&&y>=h.y&&y<h.y+h.h)found=h.id;}if(found!==hover){hover=found;redraw();}}
function onidleout(){hover=null;redraw();}
function onresize(){redraw();}
/* the device is being deleted: send nothing to Live any more */
function notifydeleted(){liveHostReady=false;if(renameTask)renameTask.cancel();renameTask=null;if(hitTask)hitTask.cancel();hitTask=null;if(macroTask)macroTask.cancel();if(kitTask)kitTask.cancel();if(voiceTask)voiceTask.cancel();clearModulation();cancelentry();if(saveTask)saveTask.cancel();if(baseTask)baseTask.cancel();killpads();if(commitTask)commitTask.cancel();if(fallbackTask)fallbackTask.cancel();if(refreshTask)refreshTask.cancel();if(restoreTask)restoreTask.cancel();if(applyTask)applyTask.cancel();}

/* ===== layout view =====
   Every page has its own zone below the device view.
   "layoutmode 1" spreads all pages over their zones,
   "layoutmode 0" puts them back into the device view.
   The zone always follows from the scripting name (PERC_N_..., PERC_Edit_..., PERC_VM_...). */
var layoutMode=false,Z_TOP=250,Z_COL=720,Z_ROW=200,Z_SPLIT=200,DEV_W=700,DEV_H=169;
function layoutZone(name){
 var m;name=String(name||"");
 if((m=/^PERC_(?:Title|Page)_([0-3])_([0-6a])_/.exec(name)))return m[1]==="3"?[2,3]:[Number(m[1]),m[1]==="2"||m[2]==="a"?0:Number(m[2])];
 if(name==="PERC_TabKit")return [2,3];
 if(name==="PERC_Gain"||name==="PERC_Edit_gain"||/^PERC_Section_1_/.test(name))return [1,0];
 if(/^PERC_Section_2_/.test(name))return [2,0];
 if((m=/^PERC_VM_(\d)_\d_(?:Target|Amount)$/.exec(name)))return [0,Number(m[1])];
 if(!(m=/^PERC_(?:N|Edit|Label)_(\d+)$/.exec(name)))return null;
 var key=Number(m[1]),id=idFor(key),open=key!==id,v;
 if(id>=1000)return [2,0];
 if(key===29)return [2,1];if(key===228)return [2,2];
 if(id>=79)return [1,0];
 if(id>=49){v=[0,3,1,4,6,2][Math.floor((id-49)/5)];return [1,open?5:v];}
 if(id<=8)return [0,0];if(id<=17)return [0,3];if(id<=26)return [0,1];
 if(id<=35)return [0,open?5:4];if(id<=44)return [0,6];return [0,2];
}
function layoutItems(){
 var a=[],o=hostPatcher?hostPatcher.firstobject:null;
 while(o){var z=layoutZone(o.varname);if(z)a.push({o:o,name:String(o.varname),x:z[0]*Z_COL,y:Z_TOP+z[1]*Z_ROW});o=o.nextobject;}
 return a;
}
function layoutRect(o){var r=o.getboxattr("presentation_rect");return r&&r.length>=4?[Number(r[0]),Number(r[1]),Number(r[2]),Number(r[3])]:null;}
function layoutPlace(item,r){
 outlet(7,"script","sendbox",item.name,"presentation_rect",r[0],r[1],r[2],r[3]);
 var now=layoutRect(item.o);
 if(now&&(Math.abs(now[0]-r[0])>.5||Math.abs(now[1]-r[1])>.5))item.o.setboxattr("presentation_rect",r);
}
function layoutSpread(items){
 for(var i=0;i<items.length;i++){var t=items[i],r=layoutRect(t.o);
  if(r&&r[1]<Z_SPLIT)layoutPlace(t,[r[0]+t.x,r[1]+t.y,r[2],r[3]]);
  outlet(7,"script","show",t.name);}
}
function layoutFold(items){
 for(var i=0;i<items.length;i++){var t=items[i],r=layoutRect(t.o);if(!r||r[1]<Z_SPLIT)continue;
  layoutPlace(t,[clamp(Math.round(r[0]-t.x),0,Math.max(0,DEV_W-r[2])),clamp(Math.round(r[1]-t.y),0,Math.max(0,DEV_H-r[3])),r[2],r[3]]);}
}
function layoutVisibility(items){
 for(var i=0;i<items.length;i++)if(!items[i].o.hidden)outlet(7,"script","hide",items[i].name);
 visibleNative={};entryFields={};entryPending={};layoutSignature="";uiPage=-1;titleSignature="";titleNames=null;tabShown=null;
 for(var row=0;row<3;row++){outlet(7,"script","show","PERC_VM_"+state.voice+"_"+row+"_Target");outlet(7,"script","show","PERC_VM_"+state.voice+"_"+row+"_Amount");}
 perfVoice=state.voice;redraw();
}
function layoutmode(on){
 var items=layoutItems();
 if(Number(on)){layoutMode=true;layoutSpread(items);}
 else{layoutFold(items);layoutMode=false;layoutVisibility(items);}
}
function layoutcheck(){try{layoutmode(0);}catch(e){layoutMode=false;post("PERC Layout: "+e+"\n");}}
/* Headings and lines: PERC_Title_<page 0-2>_<voice 0-6 or a = all>_<name>.
   They are shown and hidden together with tab and voice. */
var titleNames=null,titleSignature="";
function showTitles(){
 if(layoutMode||!hostPatcher)return;
 var sig=state.group+":"+state.voice;if(sig===titleSignature)return;titleSignature=sig;
 if(!titleNames){titleNames=[];for(var o=hostPatcher.firstobject;o;o=o.nextobject){var m=/^PERC_(?:Title|Page)_([0-3])_([0-6a])_/.exec(String(o.varname||""));if(m)titleNames.push([String(o.varname),Number(m[1]),m[2]]);}}
 for(var i=0;i<titleNames.length;i++){var t=titleNames[i],on=t[1]===state.group&&(t[1]>=2||t[2]==="a"||Number(t[2])===state.voice);
  outlet(7,"script",on?"show":"hide",t[0]);}
}
/* Time only applies in Free mode, Rate only in Sync mode. */
var syncShown=null;
function showSync(){
 var s=fxparams[1003].value>=.5;if(s===syncShown)return;syncShown=s;
 var a=["PERC_N_1001","PERC_Edit_1001","PERC_N_1004","PERC_Edit_1004"];
 for(var i=0;i<4;i++)setUsable(a[i],(i<2)!==s);
}
/* Reset: current voice (sound and its mix) back to the preset values, can be undone. */
function resetvoice(){
 if(!ready||pending||swapping)return;
 var v=state.voice,a=soundOrder[soundGroups[v]].slice(),old={},todo=[],lo=49+mixIndex[v]*5;for(var j=lo;j<lo+5;j++)a.push(j);
 for(var i=0;i<a.length;i++){
  var id=a[i],p=params[id];if(!p||!presetDefaults.hasOwnProperty(id)||v===4&&id===29||v===5&&id===28)continue;
  var d=presetDefaults[id],now=p.value===null?null:baseNativeValue(keyFor(id,v),p.value);
  if(now===d||now!==null&&d!==null&&Math.abs(now-d)<1e-5)continue;
  old[id]=now===null?null:exactValue(v,id,now);todo.push(id);
 }
 if(!todo.length)return;pushUndo(v,old);for(var k=0;k<todo.length;k++)resetparam(todo[k]);
}
/* Preset modulation: state.kit is the chosen preset, modKit the one modulated right now (or null).
   Meanwhile the user's settings of the chosen preset stay untouched in modBank. */
/* the user's settings per preset, as long as the device is loaded */
var kitMemory={},lastRename=-10000;
var modKit=null,modBank=null,kitBase=0,kitOff=0,kitTask=null,kitWait=0;
function playKit(){return modKit===null?state.kit:modKit;}
function presetedit(n){
 n=Math.round(Number(n));if(!isFinite(n)||n<0||n>=kits.length)return;
 /* old set: while loading, the menu still reports the old number */
 if(oldKit>=0&&n===oldKit&&n!==state.kit&&Date.now()<oldKitUntil){oldKit=-1;outlet(2,"set",state.kit);return;}
 kitBase=n;if(!ready){selectpreset(n);return;}
 kitLater(1);
}
function kitLater(ms){if(kitTask)return;kitTask=new Task(kitStep,this);kitTask.schedule(ms);}
function kitStep(){
 kitTask=null;var base=kitBase,n=clamp(base+kitOff,0,kits.length-1),target=n===base?null:n;
 if(base!==state.kit){
  /* finish the running load first, then take the latest value */
  if((pending||swapping)&&kitWait<25){kitWait++;kitLater(60);return;}
  if(Object.keys(state.edits).length||hatEditsExist())kitMemory[state.kit]={edits:state.edits,hats:state.hats};
  delete kitMemory[initKit]; /* Init is always fresh */
  var kept=kitMemory[base];delete kitMemory[base];
  state.kit=base;state.edits=kept?kept.edits:{};state.hats=kept?kept.hats:{4:{},5:{}};modKit=null;modBank=null;
  if(target!==null)beginMod(target);
  kitWait=0;restore();deferSave();return;
 }
 if(target===modKit){kitWait=0;return;}
 if((pending||swapping)&&kitWait<25){kitWait++;kitLater(60);return;}
 kitWait=0;undoStack=undoStack.filter(function(u){return u.kit===state.kit;});keepUndo=true;
 if(target===null){state.edits=modBank.edits;state.hats=modBank.hats;modKit=null;modBank=null;}
 else beginMod(target);
 restore();
}
function beginMod(n){if(!modBank)modBank={edits:state.edits,hats:state.hats};modKit=n;state.edits={};state.hats={4:{},5:{}};}
/* greyed-out elements do not take mouse clicks either */
function setUsable(name,on){outlet(7,"script","send",name,"active",on?1:0);outlet(7,"script","sendbox",name,"ignoreclick",on?0:1);}

/* ===== kit mode =====
   All seven voices play at the same time; state.voice only selects what is being edited.
   Closed and open hat share engine parameters, so the engine switches them per hit. */
var kitMode=false,KIT_NOTE=[36,38,39,48,42,46,49];
function playmode(n){
 var on=Number(n)===1;if(on===kitMode)return;
 clearVelocity(true);killpads();
 kitMode=on;outlet(3,"mode",on?1:0);if(ready)send("route_mode",on?1:0);
 if(!on&&state.group===3)state.group=0;
 if(ready&&!pending){buildMacros();applyMacros();rebuildHits();}
 if(ready)redraw();
 updateVelocityAvailability();requestRename();
}
function kitBaseValue(voice,id){
 if(hatId(id)&&isHat(voice)&&voice!==state.voice){var b=state.hats[voice];return b.hasOwnProperty(id)?b[id]:presetDefaults[id];}
 return params[id]?params[id].value:undefined;
}
/* back to the values of the user interface */

/* ===== macros (kit mode only) =====
   Factory presets and Init: the six macros of the engine.
   Own presets: ownMacros, per macro a list [parameter, kind, amount at 100 %].
   Kind: a = add, x = multiply, m = wave morph.
   Macros 7/8 (Delay, Reverb) raise the sends of all voices. */
var ownMacros={
"Deep Sub [kkm]":[[[45,"a",4],[46,"a",0.6],[21,"a",2]],[[3,"x",2],[11,"x",0.5],[22,"x",0.6],[24,"x",0.5],[28,"x",0.5],[29,"x",0.4],[38,"x",0.4],[48,"x",0.5],[7,"a",0.12]],[[7,"a",0.5],[15,"a",5],[6,"x",1.7],[14,"x",1.5],[0,"m",10],[9,"m",10],[18,"m",10]],[[31,"x",2],[37,"x",1.7],[36,"x",1.7],[4,"a",0.6],[12,"a",0.4],[26,"a",0.35],[20,"a",0.25]],[[81,"a",6],[82,"a",-2],[83,"a",-4]],[[79,"a",0.3],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Club Tight [kkm]":[[[45,"a",3],[46,"a",0.6],[35,"a",1],[34,"a",9]],[[3,"x",1.7],[11,"x",2.2],[22,"x",1.6],[24,"x",2],[28,"x",2],[29,"x",2.4],[38,"x",1.8],[48,"x",2]],[[7,"a",0.5],[15,"a",5],[6,"x",1.7],[14,"x",1.5]],[[31,"x",2],[37,"x",1.7],[36,"x",1.7],[4,"a",0.6],[12,"a",0.4],[26,"a",0.35],[20,"a",0.25]],[[81,"a",-17],[83,"a",2]],[[79,"a",0.4],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Lo-Fi Dust [kkm]":[[[45,"a",2],[46,"a",0.6],[8,"a",1],[17,"a",2]],[[2,"a",22],[10,"a",28],[23,"a",16],[3,"x",1.5],[11,"x",1.6],[24,"x",1.7],[38,"x",1.4]],[[16,"a",0.8],[46,"a",0.4],[14,"x",3],[1,"a",-6],[19,"a",-8],[32,"x",0.55],[40,"x",0.55]],[[30,"x",0.5],[31,"x",0.4],[37,"x",0.45],[36,"x",0.45],[4,"a",-0.7],[12,"a",-0.5],[26,"a",-0.35],[20,"a",-0.25]],[[81,"a",-15],[82,"a",6],[83,"a",-12]],[[79,"a",0.5],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Acid Room [kkm]":[[[45,"a",-4],[46,"a",0.6],[43,"a",1],[44,"a",9]],[[11,"x",2],[14,"x",2.5],[6,"x",1.8],[48,"x",1.5],[15,"a",2.5]],[[7,"a",0.5],[15,"a",5],[6,"x",1.7],[14,"x",1.5],[0,"m",10],[9,"m",10],[18,"m",10]],[[34,"a",12],[44,"a",12],[47,"a",0.5],[26,"a",0.35],[31,"x",2],[37,"x",1.7],[36,"x",1.7],[4,"a",0.6],[12,"a",0.4],[20,"a",0.25]],[[81,"a",-4],[82,"a",6]],[[79,"a",0.55],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Minimal Click [kkm]":[[[45,"a",-3],[46,"a",0.6],[21,"a",-2]],[[28,"x",3.2],[48,"x",2.8],[24,"x",0.5],[29,"x",0.5],[11,"x",1.6]],[[1,"a",7],[19,"a",6],[32,"x",2],[40,"x",2.1],[33,"a",-0.55],[41,"a",-0.55]],[[26,"a",0.45],[47,"a",0.6],[4,"a",0.6],[12,"a",0.6],[20,"a",0.3]],[[81,"a",-2],[83,"a",7]],[[79,"a",0.45],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Hard Warehouse [kkm]":[[[45,"a",3],[46,"a",-0.4],[8,"a",-1],[17,"a",-2]],[[3,"x",0.25],[11,"x",0.25],[22,"x",0.3],[24,"x",0.2],[28,"x",0.3],[29,"x",0.12],[38,"x",0.15],[48,"x",0.25]],[[7,"a",-0.8],[15,"a",-7],[6,"x",1.6],[14,"x",1.8]],[[26,"a",0.35],[47,"a",0.6],[4,"a",0.6],[12,"a",0.4],[20,"a",0.25],[31,"x",2],[37,"x",1.7],[36,"x",1.7]],[[81,"a",-17],[83,"a",2]],[[79,"a",0.5],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Trap Long [kkm]":[[[45,"a",3],[46,"a",0.6],[21,"a",-2]],[[28,"x",3.2],[48,"x",2.8],[24,"x",0.5],[29,"x",0.5],[11,"x",1.6]],[[1,"a",7],[19,"a",6],[32,"x",1.5],[40,"x",1.5],[25,"a",0.7],[5,"a",0.3],[13,"a",0.6],[4,"a",0.3]],[[30,"x",1.9],[36,"x",2],[37,"x",1.4],[20,"a",0.45],[47,"a",0.4]],[[81,"a",4],[82,"a",-5],[83,"a",5]],[[79,"a",0.4],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"House Warm [kkm]":[[[45,"a",4],[46,"a",0.6],[35,"a",1],[34,"a",9]],[[29,"x",3.5],[38,"x",2.2],[24,"x",2.4],[48,"x",1.7],[28,"x",1.6]],[[0,"m",10],[9,"m",10],[18,"m",10],[25,"a",0.7],[5,"a",0.3],[13,"a",0.6],[4,"a",0.3]],[[31,"x",2],[37,"x",1.7],[36,"x",1.7],[4,"a",0.6],[12,"a",0.4],[26,"a",0.35],[20,"a",0.25]],[[81,"a",-17],[83,"a",2]],[[79,"a",0.35],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Electro Zap [kkm]":[[[45,"a",-4],[46,"a",-0.4],[43,"a",-1],[44,"a",9],[8,"a",-2],[17,"a",-2]],[[11,"x",2],[14,"x",2.5],[6,"x",1.8],[48,"x",1.5],[15,"a",2.5]],[[7,"a",-0.8],[15,"a",-7],[6,"x",1.6],[14,"x",1.8],[32,"x",2],[40,"x",2.1],[33,"a",-0.55],[41,"a",-0.55]],[[30,"x",0.5],[31,"x",0.4],[37,"x",0.45],[36,"x",0.45],[4,"a",-0.7],[12,"a",-0.5],[26,"a",-0.35],[20,"a",-0.25]],[[81,"a",-15],[82,"a",6],[83,"a",-12]],[[79,"a",0.55],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Soft Haze [kkm]":[[[45,"a",-3],[46,"a",0.6],[21,"a",2]],[[3,"x",1.7],[11,"x",2.2],[22,"x",1.6],[24,"x",2],[28,"x",2],[29,"x",2.4],[38,"x",1.8],[48,"x",2]],[[1,"a",7],[19,"a",6],[32,"x",1.5],[40,"x",1.5],[25,"a",-0.7],[42,"a",-0.8],[33,"a",-0.35]],[[31,"x",2],[37,"x",1.7],[36,"x",1.7],[4,"a",0.6],[12,"a",0.4],[26,"a",0.25],[20,"a",0.25],[34,"a",12],[44,"a",12],[47,"a",0.5]],[[81,"a",2],[82,"a",-3],[83,"a",-14]],[[79,"a",0.3],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Industrial Clank [kkm]":[[[45,"a",-4],[46,"a",-0.4],[8,"a",1],[17,"a",-2]],[[3,"x",0.25],[11,"x",0.25],[22,"x",0.3],[24,"x",0.2],[28,"x",0.3],[29,"x",0.12],[38,"x",0.15],[48,"x",0.25]],[[32,"x",2],[40,"x",2.1],[33,"a",-0.55],[41,"a",-0.55],[7,"a",0.5],[15,"a",5],[6,"x",1.7],[14,"x",1.5]],[[30,"x",0.5],[31,"x",0.4],[37,"x",0.45],[36,"x",0.45],[4,"a",-0.7],[12,"a",-0.5],[26,"a",-0.35],[20,"a",-0.25]],[[81,"a",-4],[82,"a",6]],[[79,"a",0.6],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Broken Glitch [kkm]":[[[45,"a",2],[46,"a",-0.4],[21,"a",-2]],[[2,"a",22],[10,"a",28],[23,"a",16],[3,"x",1.5],[11,"x",1.6],[24,"x",1.7],[38,"x",1.4]],[[0,"m",10],[9,"m",10],[18,"m",10],[16,"a",0.8],[46,"a",0.4],[14,"x",3]],[[30,"x",1.9],[36,"x",2],[37,"x",1.4],[20,"a",0.45],[47,"a",0.4]],[[81,"a",-15],[82,"a",6],[83,"a",-12]],[[79,"a",0.6],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Robot Funk [kkm]":[[[45,"a",-4],[46,"a",0.6],[43,"a",-1],[44,"a",9],[8,"a",-2],[17,"a",-2]],[[3,"x",0.45],[11,"x",0.35],[22,"x",0.4],[24,"x",0.35],[28,"x",0.4],[29,"x",0.25],[38,"x",0.3],[39,"x",0.4],[48,"x",0.4]],[[7,"a",0.5],[15,"a",5],[6,"x",1.7],[14,"x",1.5],[1,"a",7],[19,"a",6],[32,"x",1.5],[40,"x",1.5]],[[26,"a",0.45],[47,"a",0.6],[4,"a",0.6],[12,"a",0.6],[20,"a",0.3]],[[81,"a",-4],[82,"a",6]],[[79,"a",0.45],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Night Drive [kkm]":[[[45,"a",3],[46,"a",0.6],[35,"a",1],[34,"a",9]],[[29,"x",3.5],[38,"x",2.2],[24,"x",2.4],[48,"x",1.7],[28,"x",1.6]],[[0,"m",10],[9,"m",10],[18,"m",10],[16,"a",0.8],[46,"a",0.4],[14,"x",3]],[[30,"x",0.5],[31,"x",0.4],[37,"x",0.45],[36,"x",0.45],[4,"a",-0.7],[12,"a",-0.5],[26,"a",-0.35],[20,"a",-0.25]],[[81,"a",2],[82,"a",-3],[83,"a",-14]],[[79,"a",0.4],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Laser Grid [kkm]":[[[45,"a",-4],[46,"a",-0.4],[8,"a",-2],[17,"a",-2]],[[2,"a",22],[10,"a",28],[23,"a",16],[3,"x",1.5],[11,"x",1.6],[24,"x",1.7],[38,"x",1.4]],[[7,"a",-0.8],[15,"a",-7],[6,"x",1.6],[14,"x",1.8],[0,"m",10],[9,"m",10],[18,"m",10]],[[26,"a",0.45],[47,"a",0.4],[4,"a",0.6],[12,"a",0.6],[20,"a",0.45],[30,"x",1.9],[36,"x",2],[37,"x",1.4]],[[81,"a",4],[82,"a",-5],[83,"a",5]],[[79,"a",0.5],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Circuit Pop [kkm]":[[[45,"a",4],[46,"a",0.6],[35,"a",1],[34,"a",7],[43,"a",1],[44,"a",11]],[[3,"x",1.7],[11,"x",2.2],[22,"x",1.6],[24,"x",2],[28,"x",2],[29,"x",2.4],[38,"x",1.8],[48,"x",2]],[[1,"a",7],[19,"a",6],[32,"x",1.5],[40,"x",1.5],[0,"m",10],[9,"m",10],[18,"m",10]],[[34,"a",12],[44,"a",12],[47,"a",0.5],[26,"a",0.25]],[[81,"a",-2],[83,"a",7]],[[79,"a",0.35],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Voltage [kkm]":[[[45,"a",3],[46,"a",-0.4],[21,"a",-2]],[[3,"x",2],[11,"x",0.5],[22,"x",0.6],[24,"x",0.5],[28,"x",0.5],[29,"x",0.4],[38,"x",0.4],[48,"x",0.5],[7,"a",0.12]],[[7,"a",0.5],[15,"a",5],[6,"x",1.7],[14,"x",1.5],[1,"a",-6],[19,"a",-8],[32,"x",0.55],[40,"x",0.55]],[[31,"x",2],[37,"x",1.7],[36,"x",1.7],[4,"a",0.6],[12,"a",0.4],[26,"a",0.35],[20,"a",0.25]],[[81,"a",6],[82,"a",-2],[83,"a",-4]],[[79,"a",0.55],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Dub Chamber [kkm]":[[[45,"a",2],[46,"a",0.6],[8,"a",2],[17,"a",2]],[[29,"x",3.5],[38,"x",2.2],[24,"x",2.4],[48,"x",1.7],[28,"x",1.6]],[[1,"a",-6],[19,"a",-8],[32,"x",0.55],[40,"x",0.55],[25,"a",-0.7],[42,"a",-0.8],[33,"a",-0.35]],[[30,"x",0.5],[31,"x",0.4],[37,"x",0.45],[36,"x",0.45],[4,"a",-0.7],[12,"a",-0.5],[26,"a",-0.35],[20,"a",-0.25]],[[81,"a",-17],[83,"a",2]],[[79,"a",0.35],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Dub Siren [kkm]":[[[45,"a",-4],[46,"a",0.6],[21,"a",2]],[[11,"x",2],[14,"x",2.5],[6,"x",1.8],[48,"x",1.5],[15,"a",2.5]],[[7,"a",-0.8],[15,"a",-7],[6,"x",1.6],[14,"x",1.8],[1,"a",7],[19,"a",6],[32,"x",1.5],[40,"x",1.5]],[[34,"a",12],[44,"a",12],[47,"a",0.5],[26,"a",0.25]],[[81,"a",-15],[82,"a",6],[83,"a",-12]],[[79,"a",0.4],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Steppers [kkm]":[[[45,"a",-3],[46,"a",0.6],[35,"a",1],[34,"a",9]],[[3,"x",2],[11,"x",0.5],[22,"x",0.6],[24,"x",0.5],[28,"x",0.5],[29,"x",0.4],[38,"x",0.4],[48,"x",0.5],[7,"a",0.12]],[[25,"a",0.7],[5,"a",0.3],[13,"a",0.6],[4,"a",0.3],[0,"m",10],[9,"m",10],[18,"m",10]],[[30,"x",1.9],[36,"x",2],[37,"x",1.4],[20,"a",0.45],[47,"a",0.4]],[[81,"a",6],[82,"a",-2],[83,"a",-4]],[[79,"a",0.4],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Jungle Break [kkm]":[[[45,"a",2],[46,"a",0.6],[21,"a",-2]],[[3,"x",0.25],[11,"x",0.25],[22,"x",0.3],[24,"x",0.2],[28,"x",0.3],[29,"x",0.12],[38,"x",0.15],[48,"x",0.25]],[[1,"a",7],[19,"a",6],[32,"x",1.5],[40,"x",1.5],[7,"a",0.5],[15,"a",5],[6,"x",1.7],[14,"x",1.5]],[[26,"a",0.35],[47,"a",0.6],[4,"a",0.6],[12,"a",0.4],[20,"a",0.25],[31,"x",2],[37,"x",1.7],[36,"x",1.7]],[[81,"a",-17],[83,"a",2]],[[79,"a",0.55],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Roller 174 [kkm]":[[[45,"a",-3],[46,"a",0.6],[35,"a",1],[34,"a",7],[43,"a",1],[44,"a",11]],[[28,"x",3.2],[48,"x",2.8],[24,"x",0.5],[29,"x",0.5],[11,"x",1.6]],[[25,"a",0.7],[5,"a",0.3],[13,"a",0.6],[4,"a",0.3],[0,"m",10],[9,"m",10],[18,"m",10]],[[31,"x",2],[37,"x",1.7],[36,"x",1.7],[4,"a",0.6],[12,"a",0.4],[26,"a",0.35],[20,"a",0.25]],[[81,"a",4],[82,"a",-5],[83,"a",5]],[[79,"a",0.45],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Neuro Step [kkm]":[[[45,"a",3],[46,"a",-0.4],[8,"a",-2],[17,"a",-2]],[[2,"a",22],[10,"a",28],[23,"a",16],[3,"x",1.5],[11,"x",1.6],[24,"x",1.7],[38,"x",1.4]],[[16,"a",0.8],[46,"a",0.4],[14,"x",1.8],[7,"a",-0.8],[15,"a",-7],[6,"x",1.6]],[[34,"a",12],[44,"a",12],[47,"a",0.6],[26,"a",0.45],[4,"a",0.6],[12,"a",0.6],[20,"a",0.3]],[[81,"a",-4],[82,"a",6]],[[79,"a",0.5],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Liquid Air [kkm]":[[[45,"a",-3],[46,"a",0.6],[43,"a",1],[44,"a",9]],[[3,"x",1.7],[11,"x",2.2],[22,"x",1.6],[24,"x",2],[28,"x",2],[29,"x",2.4],[38,"x",1.8],[48,"x",2]],[[0,"m",10],[9,"m",10],[18,"m",10],[25,"a",-0.7],[42,"a",-0.8],[33,"a",-0.35]],[[34,"a",12],[44,"a",12],[47,"a",0.5],[26,"a",0.35],[31,"x",2],[37,"x",1.7],[36,"x",1.7],[4,"a",0.6],[12,"a",0.4],[20,"a",0.25]],[[81,"a",2],[82,"a",-3],[83,"a",-14]],[[79,"a",0.3],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Garage Skip [kkm]":[[[45,"a",-4],[46,"a",0.6],[21,"a",-2]],[[3,"x",0.45],[11,"x",0.35],[22,"x",0.4],[24,"x",0.35],[28,"x",0.4],[29,"x",0.25],[38,"x",0.3],[39,"x",0.4],[48,"x",0.4]],[[25,"a",0.7],[5,"a",0.3],[13,"a",0.6],[4,"a",0.3],[1,"a",-6],[19,"a",-8],[32,"x",0.55],[40,"x",0.55]],[[26,"a",0.45],[47,"a",0.6],[4,"a",0.6],[12,"a",0.6],[20,"a",0.3]],[[81,"a",-2],[83,"a",7]],[[79,"a",0.4],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Bunker 5AM [kkm]":[[[45,"a",4],[46,"a",-0.4],[35,"a",1],[34,"a",7],[43,"a",1],[44,"a",11]],[[29,"x",3.5],[38,"x",2.2],[24,"x",2.4],[48,"x",1.7],[28,"x",1.6]],[[32,"x",2],[40,"x",2.1],[33,"a",-0.55],[41,"a",-0.55],[7,"a",-0.8],[15,"a",-7],[6,"x",1.6],[14,"x",1.8]],[[30,"x",0.5],[31,"x",0.4],[37,"x",0.45],[36,"x",0.45],[4,"a",-0.7],[12,"a",-0.5],[26,"a",-0.35],[20,"a",-0.25]],[[81,"a",-17],[83,"a",2]],[[79,"a",0.5],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Tribal Loop [kkm]":[[[45,"a",2],[46,"a",0.6],[21,"a",2],[35,"a",1],[34,"a",9]],[[11,"x",2],[14,"x",2.5],[6,"x",1.8],[48,"x",1.5],[15,"a",2.5]],[[1,"a",7],[19,"a",6],[32,"x",1.5],[40,"x",1.5],[16,"a",0.8],[46,"a",0.4],[14,"x",3]],[[30,"x",1.9],[36,"x",2],[37,"x",1.4],[20,"a",0.45],[47,"a",0.4]],[[81,"a",4],[82,"a",-5],[83,"a",5]],[[79,"a",0.35],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Rubber Band [kkm]":[[[45,"a",-4],[46,"a",0.6],[21,"a",2]],[[3,"x",0.25],[11,"x",0.25],[22,"x",0.3],[24,"x",0.2],[28,"x",0.3],[29,"x",0.12],[38,"x",0.15],[48,"x",0.25]],[[7,"a",-0.8],[15,"a",-7],[6,"x",1.6],[14,"x",1.8],[25,"a",0.7],[5,"a",0.3],[13,"a",0.6],[4,"a",0.3]],[[31,"x",2],[37,"x",1.7],[36,"x",1.7],[4,"a",0.6],[12,"a",0.4],[26,"a",0.35],[20,"a",0.25]],[[81,"a",4],[82,"a",-5],[83,"a",5]],[[79,"a",0.35],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Basement Tape [kkm]":[[[45,"a",3],[46,"a",0.6],[8,"a",1],[17,"a",2]],[[3,"x",2],[11,"x",0.5],[22,"x",0.6],[24,"x",0.5],[28,"x",0.5],[29,"x",0.4],[38,"x",0.4],[48,"x",0.5],[7,"a",0.12]],[[1,"a",-6],[19,"a",-8],[32,"x",0.55],[40,"x",0.55],[16,"a",0.8],[46,"a",0.4],[14,"x",3]],[[26,"a",0.45],[47,"a",0.6],[4,"a",0.6],[12,"a",0.6],[20,"a",0.3]],[[81,"a",-15],[82,"a",6],[83,"a",-12]],[[79,"a",0.45],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Chrome Heart [kkm]":[[[45,"a",-4],[46,"a",-0.4],[43,"a",-1],[44,"a",9]],[[3,"x",0.25],[11,"x",0.25],[22,"x",0.3],[24,"x",0.2],[28,"x",0.3],[29,"x",0.12],[38,"x",0.15],[48,"x",0.25]],[[32,"x",2],[40,"x",2.1],[33,"a",-0.55],[41,"a",-0.55],[0,"m",10],[9,"m",10],[18,"m",10]],[[26,"a",0.35],[47,"a",0.6],[4,"a",0.6],[12,"a",0.4],[20,"a",0.25],[31,"x",2],[37,"x",1.7],[36,"x",1.7]],[[81,"a",-2],[83,"a",7]],[[79,"a",0.45],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Wet Concrete [kkm]":[[[45,"a",4],[46,"a",0.6],[21,"a",-2]],[[3,"x",0.25],[11,"x",0.25],[22,"x",0.3],[24,"x",0.2],[28,"x",0.3],[29,"x",0.12],[38,"x",0.15],[48,"x",0.25]],[[1,"a",-6],[19,"a",-8],[32,"x",0.55],[40,"x",0.55],[25,"a",-0.7],[42,"a",-0.8],[33,"a",-0.35]],[[30,"x",1.9],[36,"x",2],[37,"x",1.4],[20,"a",0.45],[47,"a",0.4]],[[81,"a",2],[82,"a",-3],[83,"a",-14]],[[79,"a",0.45],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Pocket Rocket [kkm]":[[[45,"a",-3],[46,"a",0.6],[35,"a",1],[34,"a",7],[43,"a",1],[44,"a",11]],[[3,"x",1.7],[11,"x",2.2],[22,"x",1.6],[24,"x",2],[28,"x",2],[29,"x",2.4],[38,"x",1.8],[48,"x",2]],[[7,"a",0.5],[15,"a",5],[6,"x",1.7],[14,"x",1.5],[1,"a",7],[19,"a",6],[32,"x",1.5],[40,"x",1.5]],[[26,"a",0.35],[47,"a",0.6],[4,"a",0.6],[12,"a",0.4],[20,"a",0.25],[31,"x",2],[37,"x",1.7],[36,"x",1.7]],[[81,"a",6],[82,"a",-2],[83,"a",-4]],[[79,"a",0.4],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Cold Storage [kkm]":[[[45,"a",2],[46,"a",-0.4],[21,"a",-2]],[[28,"x",3.2],[48,"x",2.8],[24,"x",0.5],[29,"x",0.5],[11,"x",1.6]],[[32,"x",2],[40,"x",2.1],[33,"a",-0.35],[41,"a",-0.55],[25,"a",-0.7],[42,"a",-0.8]],[[30,"x",0.5],[31,"x",0.4],[37,"x",0.45],[36,"x",0.45],[4,"a",-0.7],[12,"a",-0.5],[26,"a",-0.35],[20,"a",-0.25]],[[81,"a",2],[82,"a",-3],[83,"a",-14]],[[79,"a",0.35],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Sub Station [kkm]":[[[45,"a",3],[46,"a",0.6],[35,"a",1],[34,"a",9]],[[3,"x",0.25],[11,"x",0.25],[22,"x",0.3],[24,"x",0.2],[28,"x",0.3],[29,"x",0.12],[38,"x",0.15],[48,"x",0.25]],[[7,"a",0.5],[15,"a",5],[6,"x",1.7],[14,"x",3],[16,"a",0.8],[46,"a",0.4]],[[31,"x",2],[37,"x",1.7],[36,"x",1.7],[4,"a",0.6],[12,"a",0.4],[26,"a",0.35],[20,"a",0.25]],[[81,"a",4],[82,"a",-5],[83,"a",5]],[[79,"a",0.35],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Paper Cut [kkm]":[[[45,"a",-3],[46,"a",0.6],[8,"a",-2],[17,"a",-1]],[[2,"a",22],[10,"a",28],[23,"a",16],[3,"x",1.5],[11,"x",1.6],[24,"x",0.5],[38,"x",1.4],[28,"x",3.2],[48,"x",2.8],[29,"x",0.5]],[[1,"a",7],[19,"a",6],[32,"x",1.5],[40,"x",1.5],[25,"a",0.7],[5,"a",0.3],[13,"a",0.6],[4,"a",0.3]],[[31,"x",2],[37,"x",1.7],[36,"x",1.7],[4,"a",0.6],[12,"a",0.4],[26,"a",0.25],[20,"a",0.25],[34,"a",12],[44,"a",12],[47,"a",0.5]],[[81,"a",-15],[82,"a",6],[83,"a",-12]],[[79,"a",0.5],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Neon Sweat [kkm]":[[[45,"a",4],[46,"a",0.6],[21,"a",-2],[43,"a",1],[44,"a",9]],[[3,"x",0.45],[11,"x",0.35],[22,"x",0.4],[24,"x",0.35],[28,"x",0.4],[29,"x",0.25],[38,"x",0.3],[39,"x",0.4],[48,"x",0.4]],[[0,"m",10],[9,"m",10],[18,"m",10],[7,"a",0.5],[15,"a",5],[6,"x",1.7],[14,"x",1.5]],[[30,"x",1.9],[36,"x",2],[37,"x",1.4],[20,"a",0.45],[47,"a",0.4]],[[81,"a",-4],[82,"a",6]],[[79,"a",0.45],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Iron Lung [kkm]":[[[45,"a",-4],[46,"a",-0.4],[8,"a",1],[17,"a",-2]],[[3,"x",0.45],[11,"x",0.35],[22,"x",0.4],[24,"x",0.35],[28,"x",0.4],[29,"x",0.25],[38,"x",0.3],[39,"x",0.4],[48,"x",0.4]],[[7,"a",-0.8],[15,"a",-7],[6,"x",1.6],[14,"x",1.8],[32,"x",2],[40,"x",2.1],[33,"a",-0.55],[41,"a",-0.55]],[[31,"x",2],[37,"x",1.7],[36,"x",1.7],[4,"a",0.6],[12,"a",0.4],[26,"a",0.35],[20,"a",0.25]],[[81,"a",-15],[82,"a",6],[83,"a",-12]],[[79,"a",0.5],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Glass Floor [kkm]":[[[45,"a",2],[46,"a",0.6],[21,"a",2]],[[3,"x",1.7],[11,"x",2.2],[22,"x",1.6],[24,"x",2],[28,"x",2],[29,"x",2.4],[38,"x",1.8],[48,"x",2]],[[16,"a",0.8],[46,"a",0.4],[14,"x",3],[0,"m",10],[9,"m",10],[18,"m",10]],[[26,"a",0.45],[47,"a",0.6],[4,"a",0.6],[12,"a",0.6],[20,"a",0.3]],[[81,"a",2],[82,"a",-3],[83,"a",-14]],[[79,"a",0.4],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Tape Ghost [kkm]":[[[45,"a",-3],[46,"a",0.6],[35,"a",1],[34,"a",9]],[[11,"x",2],[14,"x",2.5],[6,"x",1.8],[48,"x",1.5],[15,"a",2.5]],[[25,"a",-0.7],[42,"a",-0.8],[33,"a",-0.35],[1,"a",7],[19,"a",6],[32,"x",1.5],[40,"x",1.5]],[[31,"x",2],[37,"x",1.7],[36,"x",1.7],[4,"a",0.6],[12,"a",0.4],[26,"a",0.35],[20,"a",0.25]],[[81,"a",-2],[83,"a",7]],[[79,"a",0.4],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Kiosk Dub [kkm]":[[[45,"a",3],[46,"a",0.6],[43,"a",1],[44,"a",9],[21,"a",2]],[[2,"a",22],[10,"a",28],[23,"a",16],[3,"x",1.5],[11,"x",1.6],[24,"x",1.7],[38,"x",1.4]],[[1,"a",-6],[19,"a",-8],[32,"x",0.55],[40,"x",0.55],[25,"a",0.7],[5,"a",0.3],[13,"a",0.6],[4,"a",0.3]],[[26,"a",0.45],[47,"a",0.4],[4,"a",0.6],[12,"a",0.6],[20,"a",0.45],[30,"x",1.9],[36,"x",2],[37,"x",1.4]],[[81,"a",-15],[82,"a",6],[83,"a",-12]],[[79,"a",0.35],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Sunrise Set [kkm]":[[[45,"a",3],[46,"a",0.6],[35,"a",1],[34,"a",7],[43,"a",1],[44,"a",11]],[[3,"x",2],[11,"x",0.5],[22,"x",0.6],[24,"x",0.5],[28,"x",0.5],[29,"x",0.4],[38,"x",0.4],[48,"x",0.5],[7,"a",0.12]],[[1,"a",7],[19,"a",6],[32,"x",1.5],[40,"x",1.5],[0,"m",10],[9,"m",10],[18,"m",10]],[[30,"x",0.5],[31,"x",0.4],[37,"x",0.45],[36,"x",0.45],[4,"a",-0.7],[12,"a",-0.5],[26,"a",-0.35],[20,"a",-0.25]],[[81,"a",-15],[82,"a",6],[83,"a",-12]],[[79,"a",0.3],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Echo Tunnel [kkm]":[[[45,"a",-4],[46,"a",0.6],[8,"a",-1],[17,"a",-1]],[[3,"x",0.25],[11,"x",0.25],[22,"x",0.3],[24,"x",0.2],[28,"x",0.3],[29,"x",0.12],[38,"x",0.15],[48,"x",0.25]],[[16,"a",0.8],[46,"a",0.4],[14,"x",3],[25,"a",0.7],[5,"a",0.3],[13,"a",0.6],[4,"a",0.3]],[[34,"a",12],[44,"a",12],[47,"a",0.5],[26,"a",0.35],[31,"x",2],[37,"x",1.7],[36,"x",1.7],[4,"a",0.6],[12,"a",0.4],[20,"a",0.25]],[[81,"a",4],[82,"a",-5],[83,"a",5]],[[79,"a",0.4],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Dust Devil [kkm]":[[[45,"a",2],[46,"a",-0.4],[21,"a",-2]],[[28,"x",3.2],[48,"x",2.8],[24,"x",0.5],[29,"x",0.5],[11,"x",1.6]],[[7,"a",-0.8],[15,"a",-7],[6,"x",1.6],[14,"x",3],[16,"a",0.8],[46,"a",0.4]],[[31,"x",2],[37,"x",1.7],[36,"x",1.7],[4,"a",0.6],[12,"a",0.4],[26,"a",0.35],[20,"a",0.25]],[[81,"a",2],[82,"a",-3],[83,"a",-14]],[[79,"a",0.5],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Moon Boots [kkm]":[[[45,"a",-3],[46,"a",0.6],[35,"a",-1],[34,"a",9],[8,"a",2],[17,"a",1]],[[3,"x",1.7],[11,"x",2.2],[22,"x",1.6],[24,"x",2],[28,"x",2],[29,"x",2.4],[38,"x",1.8],[48,"x",2]],[[32,"x",1.5],[40,"x",1.5],[33,"a",-0.55],[41,"a",-0.55],[1,"a",7],[19,"a",6]],[[30,"x",1.9],[36,"x",2],[37,"x",1.4],[20,"a",0.45],[47,"a",0.4]],[[81,"a",-2],[83,"a",7]],[[79,"a",0.4],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Static Rain [kkm]":[[[45,"a",2],[46,"a",-0.4],[35,"a",-1],[34,"a",9]],[[3,"x",0.45],[11,"x",0.35],[22,"x",0.4],[24,"x",0.35],[28,"x",0.4],[29,"x",0.25],[38,"x",0.3],[39,"x",0.4],[48,"x",0.4]],[[32,"x",2],[40,"x",2.1],[33,"a",-0.55],[41,"a",-0.55],[0,"m",10],[9,"m",10],[18,"m",10]],[[30,"x",0.5],[31,"x",0.4],[37,"x",0.45],[36,"x",0.45],[4,"a",-0.7],[12,"a",-0.5],[26,"a",-0.35],[20,"a",-0.25]],[[81,"a",4],[82,"a",-5],[83,"a",5]],[[79,"a",0.5],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Velvet Hammer [kkm]":[[[45,"a",4],[46,"a",0.6],[43,"a",1],[44,"a",9]],[[3,"x",0.25],[11,"x",0.25],[22,"x",0.3],[24,"x",0.2],[28,"x",0.3],[29,"x",0.12],[38,"x",0.15],[48,"x",0.25]],[[25,"a",0.7],[5,"a",0.3],[13,"a",0.6],[4,"a",0.3],[7,"a",0.5],[15,"a",5],[6,"x",1.7],[14,"x",1.5]],[[26,"a",0.45],[47,"a",0.6],[4,"a",0.6],[12,"a",0.6],[20,"a",0.3]],[[81,"a",6],[82,"a",-2],[83,"a",-4]],[[79,"a",0.45],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]],
"Final Boss [kkm]":[[[45,"a",-4],[46,"a",-0.4],[35,"a",-1],[34,"a",7],[43,"a",-1],[44,"a",11],[8,"a",-2],[17,"a",-2]],[[29,"x",3.5],[38,"x",2.2],[24,"x",2.4],[48,"x",1.7],[28,"x",1.6]],[[7,"a",-0.8],[15,"a",-7],[6,"x",1.6],[14,"x",3],[32,"x",2],[40,"x",2.1],[33,"a",-0.55],[41,"a",-0.55],[16,"a",0.8],[46,"a",0.4]],[[30,"x",0.5],[31,"x",0.4],[37,"x",0.45],[36,"x",0.45],[4,"a",-0.7],[12,"a",-0.5],[26,"a",-0.35],[20,"a",-0.25]],[[81,"a",-15],[82,"a",6],[83,"a",-12]],[[79,"a",0.5],[49,"x",0.9],[54,"x",0.9],[59,"x",0.9],[64,"x",0.9],[69,"x",0.9],[74,"x",0.9]]]
};
var fxMacros=[[[51,"a",.15],[56,"a",.5],[61,"a",.6],[66,"a",.4],[71,"a",.3],[76,"a",.7]],[[52,"a",.1],[57,"a",.5],[62,"a",.6],[67,"a",.35],[72,"a",.5],[77,"a",.6]]];
var macroPos=[0,0,0,0,0,0,0,0],macroOps={},macroSent=[],engineOut={},macroTask=null,tabShown=null;
function showTabs(){
 if(layoutMode||tabShown===kitMode)return;tabShown=kitMode;
 outlet(7,"script",kitMode?"hide":"show","PERC_Tab");outlet(7,"script",kitMode?"show":"hide","PERC_TabKit");
}
function buildMacros(){
 macroOps={};if(!kitMode)return;
 var own=ownMacros[kits[playKit()]],all=(own?own:[[],[],[],[],[],[]]).concat(fxMacros);
 for(var i=0;i<all.length;i++)for(var j=0;j<all[i].length;j++){var o=all[i][j];if(!macroOps[o[0]])macroOps[o[0]]=[];macroOps[o[0]].push([i,o[1],o[2]]);}
}
function macroApply(id,v){
 var ops=macroOps[id];if(!kitMode||!ops)return v;
 var moved=false,m=scan[id];
 for(var i=0;i<ops.length;i++){
  var t=macroPos[ops[i][0]]/100,k=ops[i][1],a=ops[i][2];if(t===0)continue;moved=true;
  if(k==="a")v+=a*t;else if(k==="x")v*=Math.pow(a,t);
  else{var f=Math.floor(v/11)*11,p=v-f;v=f+clamp(p+(p<=5?1:-1)*a*t,0,10);}
 }
 if(!moved)return v;v=clamp(v,m.lo,m.hi);return m.step?Math.round(v):v;
}
function applyMacros(){
 if(!ready||pending)return;
 var native=kitMode&&!ownMacros[kits[playKit()]];
 for(var i=0;i<6;i++){var n=native?macroPos[i]:0;if(macroSent[i]!==n&&!(macroSent[i]===undefined&&n===0&&!macroUsed)){send("macro",i+1,n);macroSent[i]=n;if(n)macroUsed=true;}}
 var todo={};for(var a in macroOps)todo[a]=true;for(var b in engineOut)if(engineOut[b]!==engineVal[b])todo[b]=true;
 if(todo[35])macroPush(35);for(var id in todo)if(Number(id)!==35)macroPush(Number(id));
 updatePercIcon();
}
var macroUsed=false;
function macroPush(id){
 var base=typeof engineVal[id]==="number"?engineVal[id]:params[id]&&params[id].value;if(typeof base!=="number")return;
 var out=macroApply(id,base),was=typeof engineOut[id]==="number"?engineOut[id]:base;
 if(Math.abs(out-was)>1e-6)send("param",id,base);
}
function macroval(i,v){
 i=Number(i);v=Number(v);if(!(i>=0&&i<8)||!isFinite(v))return;macroPos[i]=clamp(v,0,100);
 if(ready&&kitMode&&!macroTask){macroTask=new Task(function(){macroTask=null;if(!swapping)applyMacros();else macroval(i,macroPos[i]);},this);macroTask.schedule(swapping?120:15);}
}
