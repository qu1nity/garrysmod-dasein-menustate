#pragma once

class CUserCmd 
{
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

    bool HasButtons(int flags) {
        return buttons & flags;
    }

    void SetButtons(int flags) {
        buttons |= flags;
    }

    void RemoveButtons(int flags) {
        buttons &= ~flags;
    }

    CRC32_t GetChecksum() {
        CRC32_t checksum;

        CRC32::Init(&checksum);

        CRC32::ProcessBuffer(&checksum, &command_number, sizeof(command_number));
        CRC32::ProcessBuffer(&checksum, &tick_count, sizeof(tick_count));
        CRC32::ProcessBuffer(&checksum, &viewangles, sizeof(viewangles));
        CRC32::ProcessBuffer(&checksum, &forwardmove, sizeof(forwardmove));
        CRC32::ProcessBuffer(&checksum, &sidemove, sizeof(sidemove));
        CRC32::ProcessBuffer(&checksum, &upmove, sizeof(upmove));
        CRC32::ProcessBuffer(&checksum, &buttons, sizeof(buttons));
        CRC32::ProcessBuffer(&checksum, &impulse, sizeof(impulse));
        CRC32::ProcessBuffer(&checksum, &weaponselect, sizeof(weaponselect));
        CRC32::ProcessBuffer(&checksum, &weaponsubtype, sizeof(weaponsubtype));
        CRC32::ProcessBuffer(&checksum, &random_seed, sizeof(random_seed));
        CRC32::ProcessBuffer(&checksum, &mousedx, sizeof(mousedx));
        CRC32::ProcessBuffer(&checksum, &mousedy, sizeof(mousedy));

        CRC32::Final(&checksum);

        return checksum;
    }
};

class CVerifiedUserCmd
{
public:
    CUserCmd        cmd;
    CRC32_t         crc;
};