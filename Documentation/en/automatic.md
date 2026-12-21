# Automatic Operation
## Basic Principle
A train always runs on a route. A route starts on one track and ends on another track. Only one train at a time may be on a track. A train may only depart when RailControl was able to reserve the route, and with it the destination track, for this train. When the train reaches the destination track, the start track is released and can be used by another train.

For RailControl to run a train automatically, the following elements are needed:

### Locomotive
The locomotive has to be configured in RailControl, and RailControl has to know on which track it stands. To do this, set the locomotive on the start track (With left mouse click on track->set locomotive).

### Tracks
Every track on which a train can stop has to be configured as a track. Tracks that are only used to draw the layout (e.g. curves or connecting pieces) are not needed for automatic operation.

There always has to be at least one track more than there are trains in automatic operation. Otherwise no train finds a free destination track and the trains block each other. The more free tracks there are, the smoother the operation.

### Feedbacks
Every destination track needs at least one feedback assigned to the track (With right mouse click on track->edit track->feedbacks). This is the only way for RailControl to know when the train has reached the destination track. The feedback does not have to be visible on the layout.

### Routes
A route is needed for every run from one track to another track. The following is entered in the tab "Automode":

- Automode activated
- Start track with the direction in which the train leaves the start track
- Destination track with the direction in which the train enters the destination track
- At least one feedback "Stop at". This is a feedback of the destination track.

A route is only valid in one direction. If a train should also run in the opposite direction, another route is needed.

All elements between the start and the destination track – especially all switches with the required position, but also tracks on which another train could stand – have to be entered in the tab "At lock". This reserves these elements for the train and sets them correctly.

If several routes are possible from one track, RailControl chooses by itself a route whose destination track is free.

### Signals
Unlike on a real railway, signals have no relevant meaning on a model railway, because RailControl controls the locomotives directly. Signals are therefore optional. They can be assigned to a track and set to "clear" in the tab "At lock" of the route. Signals assigned to the start track are automatically set back to "stop" as soon as the train has left the start track and the track is released.

### Examples
The directory `Examples` contains three examples that can be imported with the startup argument `--import`:

- `railcontrol.automode_basics_1.sql`: A circle with three tracks A, B and C and the routes A-B, B-C and C-A. One train runs in the circle.
- `railcontrol.automode_basics_2.sql`: A circle with four tracks A1, B, C and D. Two trains run in the circle at the same time. As there is always at least one free track, the trains cannot block each other.
- `railcontrol.automode_basics_3.sql`: Like example 2, but additionally with a station with the two tracks A1 and A2. The two switches are set in the tab "At lock" of the routes A1-B, A2-B, D-A1 and D-A2. From track D, RailControl chooses by itself whether the train runs to A1 or to A2.

In all examples, an invisible feedback and a signal are assigned to every track. Every route stops at the feedback of the destination track and sets the signal of the start track to "clear".

## Quick Guide
1. Create a locomotive (../menu->Locomotives)
2. Create starting track (With right mouse click on layout->add track)
3. Create feedback for destination track (With right mouse click on layout->add feedback) (This can also be a non visible feedback)
4. Create destination track (With right mouse click on layout->add track)
5. Configure feedback to destination track (With right mouse click on layout->edit track->feedbacks)
6. Create route (With right mouse click on layout->add route) (This can also be a non visible route)
7. Configure route with start and destination track and a stop feedback (With right mouse click on route->edit track->automatic)
8. If needed configure other elements to the route (With right mouse click on route->edit route->relations)
9. Put locomotive onto track (physically on the layout)
10. Set locomotive (With left mouse click on track->set locomotive)
11. Start locomotive (With left mouse click on track->start locomotive)

