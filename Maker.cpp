#include "Maker.h"

cube_saver::cube_saver(int pillar_x_pos, int pillar_y_pos, int pillar_z_pos, mcpp::BlockType block) {
        ypos = pillar_y_pos;
        xpos = pillar_x_pos;
        zpos = pillar_z_pos;
        bid  = block;
}

void cube_saver::insert_after(cube_saver* next_block_pointer_location){
	cube_saver* tmp_next;
	tmp_next = next_block;
	next_block = next_block_pointer_location;
	next_block_pointer_location->next_block = tmp_next;
}
                                                       
cube_saver* cube_saver::get_next_block() {
	return next_block;
}

int cube_saver::get_xpos(){
   return xpos;
}

int cube_saver::get_zpos(){
   return zpos;
}

int cube_saver::get_ypos(){
   return ypos;
}

mcpp::BlockType cube_saver::get_block(){
    return bid;
}

