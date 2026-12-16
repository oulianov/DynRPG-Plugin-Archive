==========================================
Particle Effects Plugin for RPG Maker 2003
For DynRPG version 0.13 or higher
By Kazesui
==========================================

This plugin allows you to generate particle effects with comments.
Some samples are shown in the demo project


Installation
-------------

To install the plugin, make sure that you have patched your project with cherry's DynRPG patch
which can be found here: http://cherrytree.at/dynrpg

Then go to the DynPlugins folder in this demonstration project and copy both
the "ParticleEffects.dll" and "Particle.PNG" into the DynPlugins folder of your own project


Instructions
-------------

@new_effect
	this generates a new particle effect. If it's the first effect you create
	it will be effect #0. Use the command again and effect #1 will be generated,
	then #2, and so on. This is important, because you will be using their ID
	to reference them while configuring their properties.

@effect_burst( effectId, x, y )
	will draw a burst of particles using effect given by effectId at coordinates (x,y)
	the x and y coordinates are the pixel coordinates of the map. i.e. to spawn a
	particle on tile (25, 20) the pixel coordinates would be about (400, 320)
	(multiply tile coordinates with 16)

@effect_heart( effectId, x, y )
	will create a heart burst of particles at (x, y)

@effect_kill( effectId )
	will destroy all particles belonging to the chosen effect

@stop()
	will stop particles from being drawn onto the screen

@start()
	will resume particles to be drawn onto the screen

@effect_timeout( timeout )
	Sets the amount of frames it will take before the particle dies. If you wish
	to alter it from the default value, you should do so before you configure any
	other properties of the particle effect.

@effect_delay( delay )
	Sets a delay before the particle starts to fade into transparency.
	Must not have the same value as timeout.

@effect_color( red, green, blue )
	Sets the initial colour of the particles. the values for red, green and blue
	components range from 0 to 255

@effects_colorfade( red, green, blue )
	Sets the colour the particles will fade into. Values should be from 0 to 255

@effect_amount( amount )
	Sets the amount of particles which will be drawn in one burst

@effect_random( random x, random y )
	Sets random offset for where particles will be spawned upon a burst

@effect_angle ( start angle, end angle )
	Sets the angle for the particle spray.
	IMPORTANT: the start angle has to be lower than the end angle.
	Say you want a particle spray between 15 degrees and 345; This should be done
	by using the values 345 and 375.

@effect_growth( initial size, final size )
	Sets the initial particle size and the final size it will grow into by the end of the 			burst.

@effect_speed( speed, randomspeed )
	sets the speed and additional random speed of the particle.

@effect_file( filename , masking)
	allows you to chose your own picture as a particle.
	Must include the pathname, e.g. "Picture/Particle2.PNG".
	If the file you've chosen should mask away color with index 1, type "true" as the 
	second parameter.


You can also use variables to fill in numeric parameters.
to use the value of variable1 type V1 as a parameter instead of the number.