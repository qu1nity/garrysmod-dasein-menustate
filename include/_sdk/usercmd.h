#pragma once

class CUserCmd {
public:
    int             command_number;
    int             tick_count;
    Angle           viewangles;
    float           forwardmove;
    float           sidemove;
    float           upmove;
    int             buttons;
    unsigned char   impulse;
    int             weaponselect;
    int             weaponsubtype;
    int             random_seed;    
    short           mousedx;      
    short           mousedy;        
    bool            hasbeenpredicted;
    unsigned char   buttons_pressed[5];
    signed char     scroll_wheel_speed;
    bool            world_clicking;
    Vector          world_click_direction; 
    bool            is_typing; 
    Vector          motion_sensor_positions[20]; 
    bool            forced; 

public:
    bool HasButtons(int flags) {
        return buttons & flags;
    }

    void SetButtons(int flags) {
        buttons |= flags;
    }

    void RemoveButtons(int flags) {
        buttons &= ~flags;
    }

    std::uint32_t GetChecksum() {
        CRC32_t crc;

        crc32::init(&crc);

        crc32::processBuffer(&crc, &command_number, sizeof(command_number));
        crc32::processBuffer(&crc, &tick_count, sizeof(tick_count));
        crc32::processBuffer(&crc, &viewangles, sizeof(viewangles));
        crc32::processBuffer(&crc, &forwardmove, sizeof(forwardmove));
        crc32::processBuffer(&crc, &sidemove, sizeof(sidemove));
        crc32::processBuffer(&crc, &upmove, sizeof(upmove));
        crc32::processBuffer(&crc, &buttons, sizeof(buttons));
        crc32::processBuffer(&crc, &impulse, sizeof(impulse));
        crc32::processBuffer(&crc, &weaponselect, sizeof(weaponselect));
        crc32::processBuffer(&crc, &weaponsubtype, sizeof(weaponsubtype));
        crc32::processBuffer(&crc, &random_seed, sizeof(random_seed));
        crc32::processBuffer(&crc, &mousedx, sizeof(mousedx));
        crc32::processBuffer(&crc, &mousedy, sizeof(mousedy));

        crc32::final(&crc);

        return crc;
    }
};

class CVerifiedUserCmd {
public:
    CUserCmd        cmd;
    CRC32_t         crc;
};