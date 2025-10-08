#ifndef MAKER_H
#define MAKER_H

#include <algorithm>
#include <string> 
#include <mcpp/block.h>
#include <mcpp/mcpp.h>
#include <mcpp/util.h>



class cube_saver {
    private:
        cube_saver* next_block;
        mcpp::BlockType bid;
        int xpos;
        int zpos;
        int ypos;
    public:
        cube_saver() {
        xpos = INT32_MAX;    //much greater than the highest possible x value
        zpos = INT32_MAX;
        ypos = INT32_MAX;
        next_block = nullptr;
        bid = mcpp::Blocks::AIR;
        }

        cube_saver(int pillar_x_pos, int pillar_y_pos, int pillar_z_pos, mcpp::BlockType block);

        void insert_after(cube_saver* next_piller_pointer_location);
                                                        
        cube_saver* get_next_block();

        int get_xpos();

        int get_zpos();

        int get_ypos();

        mcpp::BlockType get_block();
};


#endif //MAKER_H