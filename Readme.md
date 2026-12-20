# Half Life – Week 3 | Mini Touch Piano 

For Week 3 of Half Life, I decided to design a custom PCB for a mini touch piano. The main idea was to create a small electronic instrument with six touch inputs that could eventually be used to play different musical notes

## Features

- Six touch-sensitive piano keys
- Seeed Studio XIAO ESP32-S3 microcontroller
- MCP23017 I/O expander
- 74AHC125 buffer IC
- I2C communication
- Custom piano key artwork
- Two-layer PCB
- Copper ground planes
- Through-hole components where possible for easier soldering



# Engineering Journal

##  1 – Planning and Component Selection

I started by figuring out what type of sound project I wanted to make. After thinking about a few different ideas, I decided to make a mini electronic piano.

I chose the XIAO ESP32-S3 as my main microcontroller because of its small size and capabilities. I also decided to use the MCP23017 to expand the number of available I/O pins.

I planned out six touch inputs and started figuring out how the different components would communicate with each other.

One of my main priorities was making the PCB easy to solder. From my previous PCB projects, I realized how difficult it can be to manually solder extremely small SMD components. Because of this, I tried to use through-hole components wherever possible.

##  2 – Creating the Schematic

I opened KiCad and started adding the main components to my schematic.

The main components I added were:

- XIAO ESP32-S3
- MCP23017
- 74AHC125
- Resistors
- Touch inputs
- Power and ground connections

I started connecting the components and organizing the schematic into different sections so that it would be easier to understand later.

I also worked on the I2C communication between the microcontroller and the MCP23017. I added pull-up resistors to the SDA and SCL lines, which are important for proper I2C communication.

There were quite a few connections to keep track of, especially since I was working with multiple ICs.



##  3 – Losing My Progress....

Note: I had to restart this whole project since all my files got delted. For that reason many fo the picutres that are included are not the ones of my current design. So all the images on the bottom of this Readme are the right ones.

Probably the most frustrating part of this entire project was losing my schematic and PCB progress. I ended up having to restart the design from a blank project, which was definitely not part of the dplan.Instead of spendinfdg too much time trying to recover everything, I decided to rebuild the schematic. Since I already understood most of the connections from my first attempt, rcvebuilding it was easier than starting completely from scratch.

This also gave me an opportunity to improve some of the original design decisions and organize my schematic better.One thing I definitely learned from this experience is to make backups and save my work more frequently.

##  4 – Assigning Footprints

Afdfter completing the schematic, I started assigning footprints to each component. Some of the original footprints weren't ideal for manual soldering. I changed several components to through-hole footprints, including the resistors. I also worked on finding the cvorrect footprint for the XIAO ESP32-S3 so that the module could be mounted using pin headers. This part took longer than expected because I had to make sure the footprints matched the actual physical components.

##  5 – PCB Layout

Once I finished assigning the footprints, I updated the PCB Editor from the schematic. At first, all the components were placed together outside the board outline. I started separating them and figuring out where each component should go.


## 6 – Routing the PCB

Routing was probably one of the most time-consuming parts of the project. I started connecting the components using copper traces on the front and back layers of the PCB.Some connections were difficult to route because of the number of pins on the integrated circuits and the limited space between components.Whenever I couldn't find a good route, I rearranged components or changed which copper layer I was using.


## 7 – Adding Copper Ground Zones

After routing the components, I added copper ground zones to the PCB.I assigned the zones to GND and filled them so that the available copper areas could provide ground connections.This helped reduce the amount of individual ground routing needed and made the PCB layout cleaner.

## 8 – Designing the Artwork

I didn't want the PCB to just look like a normal circuit board, so I spent some time working on its appearance. I used KiCad's drawing tools and technical layers to create the piano key design. I also added my name and a small decorative design near the bottom-right corner of the PCB.This was one of my favorite parts of the project because I could combine engineering with creativity.

## 9 – Fixing DRC Errors

After finishing most of the PCB, I ran the Design Rules Checker. At one point, I had 23 warnings, which was definitely more than I wanted to see.

I went back through the design, checked the reported issues, synchronized the PCB with the schematic, and corrected the remaining problems.


**Designed by Kartik Markan**

Made for Hack Club Half Life – Week 3.

P.S: Pictures of NEW PCB PROCESS HERE(I updated README according to my new pcb!):
e

![Image1:](Images/week3-ssch.png)

![Image2:](Images/voltagepowers.png)

![Image3:](Images/resitorpcitures.png)

![Image4:](Images/FinalImage.png)

![Image5:](Images/buttomimages.png)




