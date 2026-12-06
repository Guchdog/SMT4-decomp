#include <cstdint>

#include "engine/asd_runtime.h"

using smt4::engine::MazeCell;
using smt4::engine::MazeEngineState;
using smt4::engine::MazeGenWork;
using smt4::engine::MazeLayoutEntry;
using smt4::engine::MazeMarker;
using smt4::engine::MazePoint;

namespace {

constexpr s32 kMazeStride = 15;

constexpr u32 ADDR_MAZE_GEN_WORK = 0x004BCE8Cu;
constexpr u32 ADDR_MAP_RUNTIME_STATE = 0x0049F91Cu;
constexpr u32 ADDR_MAZE_LAYOUT_TABLE = 0x00447F40u;
constexpr u32 ADDR_MAZE_DIR_ORDERS = 0x00447EC0u;
constexpr u32 ADDR_MAZE_WALL_KINDS = 0x00447F20u;
constexpr u32 ADDR_MAZE_WALL_STYLES = 0x00447F30u;

constexpr u32 ADDR_UIENGINE_GET_CONTEXT = 0x002C2B1Cu;
constexpr u32 ADDR_RANDOM_RANGE = 0x002C0BCCu;
constexpr u32 ADDR_FLAG_CHECK_EVENT_BIT = 0x002C0BA8u;
constexpr u32 ADDR_SCRIPT_GET_MAP_ID = 0x002857E4u;
constexpr u32 ADDR_ENGINE_IS_READY = 0x00316E2Cu;
constexpr u32 ADDR_MAZE_INIT_GRID = 0x00285560u;
constexpr u32 ADDR_SCRIPT_NOTIFY_LAYOUT = 0x0028550Cu;
constexpr u32 ADDR_SCRIPT_SET_READY = 0x002854ECu;
constexpr u32 ADDR_UITEXT_FORMAT = 0x002BE7FCu;
constexpr u32 ADDR_LOAD_MODEL = 0x0029BDDCu;
constexpr u32 ADDR_ATTACH_MODEL = 0x002A06C8u;
constexpr u32 ADDR_CLONE_MODEL = 0x0028549Cu;
constexpr u32 ADDR_SCENE_COMMIT = 0x002CE434u;
constexpr u32 ADDR_SCENE_FINALIZE = 0x00284C14u;
constexpr u32 ADDR_SPAWN_EFFECT = 0x002E0200u;
constexpr u32 ADDR_CLASSIFY_VIEW = 0x002E294Cu;
constexpr u32 ADDR_EFFECT_DONE = 0x00284AA8u;

inline MazeGenWork* maze_gen_work() {
    return reinterpret_cast<MazeGenWork*>(ADDR_MAZE_GEN_WORK);
}

inline u8* map_runtime_state() {
    return reinterpret_cast<u8*>(ADDR_MAP_RUNTIME_STATE);
}

inline const MazeLayoutEntry* maze_layout_table() {
    return reinterpret_cast<const MazeLayoutEntry*>(ADDR_MAZE_LAYOUT_TABLE);
}

inline const u8 (*maze_dir_orders())[4] {
    return reinterpret_cast<const u8 (*)[4]>(ADDR_MAZE_DIR_ORDERS);
}

inline const u8* maze_wall_kinds() {
    return reinterpret_cast<const u8*>(ADDR_MAZE_WALL_KINDS);
}

inline const u8* maze_wall_styles() {
    return reinterpret_cast<const u8*>(ADDR_MAZE_WALL_STYLES);
}

inline MazeEngineState* UiEngine_GetContext() {
    return reinterpret_cast<MazeEngineState* (*)()>(ADDR_UIENGINE_GET_CONTEXT)();
}

inline u32 Random_Range(u32 max_val) {
    return reinterpret_cast<u32 (*)(u32)>(ADDR_RANDOM_RANGE)(max_val);
}

inline s32 Flag_CheckEventBit(u32 bit_id) {
    return reinterpret_cast<s32 (*)(u32)>(ADDR_FLAG_CHECK_EVENT_BIT)(bit_id);
}

inline s32 script_vm_func_002857e4() {
    return reinterpret_cast<s32 (*)()>(ADDR_SCRIPT_GET_MAP_ID)();
}

inline s32 engine_func_00316e2c() {
    return reinterpret_cast<s32 (*)()>(ADDR_ENGINE_IS_READY)();
}

inline void engine_func_00285560(s32 mode) {
    reinterpret_cast<void (*)(s32)>(ADDR_MAZE_INIT_GRID)(mode);
}

inline void script_vm_func_0028550c(u32 a0, u32 a1, u32 a2, u32 a3, u32 sp0, u32 sp4) {
    reinterpret_cast<void (*)(u32, u32, u32, u32, u32, u32)>(ADDR_SCRIPT_NOTIFY_LAYOUT)(
        a0, a1, a2, a3, sp0, sp4);
}

inline void script_vm_func_002854ec(s32 ready) {
    reinterpret_cast<void (*)(s32)>(ADDR_SCRIPT_SET_READY)(ready);
}

inline void UiText_Format(char* dst, const char* fmt, s32 arg) {
    reinterpret_cast<void (*)(char*, const char*, s32)>(ADDR_UITEXT_FORMAT)(dst, fmt, arg);
}

inline void* engine_func_0029bddc(const char* path, u32 kind) {
    return reinterpret_cast<void* (*)(const char*, u32)>(ADDR_LOAD_MODEL)(path, kind);
}

inline void engine_func_002a06c8(void* model, s32 flag) {
    reinterpret_cast<void (*)(void*, s32)>(ADDR_ATTACH_MODEL)(model, flag);
}

inline void* engine_func_0028549c(void* model, s32 flag) {
    return reinterpret_cast<void* (*)(void*, s32)>(ADDR_CLONE_MODEL)(model, flag);
}

inline void engine_func_002ce434() {
    reinterpret_cast<void (*)()>(ADDR_SCENE_COMMIT)();
}

inline void engine_func_00284c14(s32 arg) {
    reinterpret_cast<void (*)(s32)>(ADDR_SCENE_FINALIZE)(arg);
}

inline void engine_func_002e0200(u32 id, f32 x, f32 y, f32 z) {
    reinterpret_cast<void (*)(u32, f32, f32, f32)>(ADDR_SPAWN_EFFECT)(id, x, y, z);
}

inline void engine_func_002e294c(u32 unused_r0, f32 x, f32 y, f32 angle, f32 col) {
    reinterpret_cast<void (*)(u32, f32, f32, f32, f32)>(ADDR_CLASSIFY_VIEW)(
        unused_r0, x, y, angle, col);
}

inline void script_vm_func_00284aa8() {
    reinterpret_cast<void (*)()>(ADDR_EFFECT_DONE)();
}

inline MazeCell* MazeCellAt(MazeEngineState* engine, s32 row, s32 col) {
    return &engine->cells[row * kMazeStride + col];
}

inline const MazeCell* MazeCellAt(const MazeEngineState* engine, s32 row, s32 col) {
    return &engine->cells[row * kMazeStride + col];
}

bool MazeDirectionOpen(const MazeEngineState* engine, s32 x, s32 y, u8 dir) {
    switch (dir) {
    case 1:
        return MazeCellAt(engine, y, x - 1)->state == 0 &&
               MazeCellAt(engine, y, x - 2)->state == 0;
    case 2:
        return MazeCellAt(engine, y, x + 1)->state == 0 &&
               MazeCellAt(engine, y, x + 2)->state == 0;
    case 3:
        return MazeCellAt(engine, y - 1, x)->state == 0 &&
               MazeCellAt(engine, y - 2, x)->state == 0;
    default:
        return MazeCellAt(engine, y + 1, x)->state == 0 &&
               MazeCellAt(engine, y + 2, x)->state == 0;
    }
}

void MazeCarve(MazeEngineState* engine, u8 dir) {
    const s32 x = engine->cursor_x;
    const s32 y = engine->cursor_y;

    MazeCellAt(engine, y, x)->state = 2;
    switch (dir) {
    case 1:
        MazeCellAt(engine, y, x - 1)->state = 2;
        MazeCellAt(engine, y, x - 2)->state = 2;
        engine->cursor_x = static_cast<s8>(x - 2);
        break;
    case 2:
        MazeCellAt(engine, y, x + 1)->state = 2;
        MazeCellAt(engine, y, x + 2)->state = 2;
        engine->cursor_x = static_cast<s8>(x + 2);
        break;
    case 3:
        MazeCellAt(engine, y - 1, x)->state = 2;
        MazeCellAt(engine, y - 2, x)->state = 2;
        engine->cursor_y = static_cast<s8>(y - 2);
        break;
    default:
        MazeCellAt(engine, y + 1, x)->state = 2;
        MazeCellAt(engine, y + 2, x)->state = 2;
        engine->cursor_y = static_cast<s8>(y + 2);
        break;
    }
}

}  // namespace

extern "C" void h18_001aba94_candidate(void) {
    MazeEngineState* const engine = UiEngine_GetContext();
    MazeGenWork* const work = maze_gen_work();

    s32 retry = 1;
    u8 previous_direction = static_cast<u8>((Random_Range(4) + 1) & 0xFF);
    s32 extra_steps = 0;
    s32 accepted = 0;

    const s32 map_id = script_vm_func_002857e4();
    const bool ready = engine_func_00316e2c() == 1;

    if (map_id == 0 && ready) {
        goto place_models;
    }

    engine_func_00285560(0);
    work->path_count = 0;

    if (map_id != 0) {
        const MazeLayoutEntry* const layout = &maze_layout_table()[map_id];
        engine->width = static_cast<s8>(layout->width);
        engine->height = static_cast<s8>(layout->height);
        engine_func_00285560(1);
        (void)previous_direction;

        if (engine->requested_size != -1) {
            engine->requested_size = -1;
        }

        const u8* const pattern = layout->layout;
        for (s32 row = 0; row < engine->height; ++row) {
            const s32 pattern_row = row * kMazeStride;
            const s32 cell_row = row * kMazeStride;
            for (s32 col = 0; col < engine->width; ++col) {
                const u8 value = pattern[pattern_row + col];
                MazeCell* const cell = &engine->cells[cell_row + col];
                if (value == 1) {
                    cell->state = 1;
                    cell->direction = 0;
                } else {
                    cell->state = 2;
                    if (value == 2) {
                        cell->direction = 1;
                        ++engine->carved;
                    } else if (value == 3) {
                        cell->direction = 2;
                        ++engine->carved;
                    } else {
                        cell->direction = 0;
                    }
                }
            }
        }

        engine->start_x = layout->start_x;
        engine->start_y = layout->start_y;
        engine->goal_x = layout->goal_x;
        engine->goal_y = layout->goal_y;
        if (engine->start_x > 0 && engine->start_y > 0) {
            MazeCellAt(engine, engine->start_y, engine->start_x)->field_02 = 1;
        }

        MazeCellAt(engine, engine->goal_y, engine->goal_x)->field_03 = 1;

        if (layout->field_10 != 0) {
            engine->field_03a = static_cast<u8>(layout->field_10);
            engine->field_03b = static_cast<u8>(layout->field_12);
        }

        *reinterpret_cast<s32*>(map_runtime_state() + 8) = layout->field_04;
        script_vm_func_0028550c(
            static_cast<u32>(layout->field_04 & 0xFF), 0, 0, 0, 0u, 0u);

        goto reset_wall_types;
    }

    if (engine->requested_size > 0) {
        engine->width = engine->requested_size;
        engine->height = engine->requested_size;
        engine_func_00285560(1);
    }
    engine->requested_size = -1;

    do {
        u32 order = Random_Range(0x17);
        if (maze_dir_orders()[order][0] == previous_direction) {
            order = Random_Range(0x17);
        }

        for (s32 i = 0; i < 4; ++i) {
            work->direction[i] = maze_dir_orders()[order][i];
        }

        s32 passable = 0;
        for (s32 i = 0; i < 4; ++i) {
            const u8 dir = work->direction[i];
            if (MazeDirectionOpen(engine, engine->cursor_x, engine->cursor_y, dir)) {
                ++passable;
            }
        }

        if (passable >= 2) {
            extra_steps = (Random_Range(0x63) < 0x3C) ? 1 : 2;
        }

        s32 carved_this_pass = 0;
        for (s32 i = 0; i < 4; ++i) {
            const u8 dir = work->direction[i];
            const s32 x = engine->cursor_x;
            const s32 y = engine->cursor_y;
            if (!MazeDirectionOpen(engine, x, y, dir)) {
                continue;
            }

            const s32 index = work->cell_count;
            work->cell_list[index * 2] = static_cast<u8>(x);
            work->cell_list[index * 2 + 1] = static_cast<u8>(y);
            work->cell_count = index + 1;

            MazeCarve(engine, dir);

            --extra_steps;
            carved_this_pass = 1;
            accepted = 1;
            previous_direction = work->direction[i];
            if (extra_steps <= 0) {
                goto next_pass;
            }

            work->cell_list[(work->cell_count - 1) * 2] =
                static_cast<u8>(engine->cursor_x);
            work->cell_list[(work->cell_count - 1) * 2 + 1] =
                static_cast<u8>(engine->cursor_y);

            engine->cursor_x = static_cast<s8>(x);
            engine->cursor_y = static_cast<s8>(y);
        }

        if (carved_this_pass != 0) {
            goto next_pass;
        }

        if (accepted != 0) {
            if (work->path_count < 0x10) {
                MazePoint* const point = &work->points[work->path_count];
                point->x = engine->cursor_x;
                point->y = engine->cursor_y;
                point->distance = 0;
                ++work->path_count;
            }
            accepted = 0;
        }

        if (work->cell_count == 0) {
            goto finish_maze;
        }

        {
            const s32 pick = static_cast<s32>(
                Random_Range(static_cast<u32>(work->cell_count - 1)));
            engine->cursor_x = static_cast<s8>(work->cell_list[pick * 2]);
            engine->cursor_y = static_cast<s8>(work->cell_list[pick * 2 + 1]);
            --work->cell_count;

            if (work->cell_count > 0) {
                for (s32 src = 0, dst = 0; dst < work->cell_count; ++dst, ++src) {
                    if (src == pick) {
                        ++src;
                    }
                    work->cell_list[dst * 2] = work->cell_list[src * 2];
                    work->cell_list[dst * 2 + 1] = work->cell_list[src * 2 + 1];
                }
            }
        }

    next_pass:
        continue;
    } while (retry != 0);

finish_maze:
    {
        for (s32 row = 0; row < engine->height; ++row) {
            for (s32 col = 0; col < engine->width; ++col) {
                MazeCell* const cell = MazeCellAt(engine, row, col);
                cell->direction = 0;
                if (cell->state == 0) {
                    cell->state = 1;
                }
            }
        }

        engine->field_dd5 = 0;
        engine->field_dd6 = 0;
        engine->field_dd7 = 0;

        const s32 point_count = work->path_count;
        if (point_count >= 2) {
            const s32 origin_x = work->points[0].x;
            const s32 origin_y = work->points[0].y;
            for (s32 i = 1; i < point_count; ++i) {
                s32 dx = origin_x - work->points[i].x;
                s32 dy = origin_y - work->points[i].y;
                if (dx < 0) {
                    dx = -dx;
                }
                if (dy < 0) {
                    dy = -dy;
                }
                work->points[i].distance = dx + dy;
            }

            for (s32 i = 1; i < point_count - 1; ++i) {
                for (s32 j = i + 1; j < point_count; ++j) {
                    if (work->points[i].distance > work->points[j].distance) {
                        const MazePoint tmp = work->points[i];
                        work->points[i] = work->points[j];
                        work->points[j] = tmp;
                    }
                }
            }

            s32 goal_index;
            const s32 half = point_count / 2;
            if (half >= 2) {
                const s32 pick = static_cast<s32>(
                    Random_Range(static_cast<u32>(half - 1)));
                goal_index = point_count - pick - 1;
                if (work->points[goal_index].distance < 5) {
                    goal_index = point_count - 1;
                }
            } else {
                goal_index = point_count - 1;
            }

            const s32 goal_x = work->points[goal_index].x;
            const s32 goal_y = work->points[goal_index].y;
            engine->start_x = static_cast<s8>(origin_x);
            engine->start_y = static_cast<s8>(origin_y);
            engine->goal_x = static_cast<u8>(goal_x);
            engine->goal_y = static_cast<u8>(goal_y);
            MazeCellAt(engine, origin_y, origin_x)->field_02 = 1;
            MazeCellAt(engine, goal_y, goal_x)->field_03 = 1;

            if (point_count >= 3) {
                const s32 pick = static_cast<s32>(
                    Random_Range(static_cast<u32>(point_count - 3)));
                s32 seen = 0;
                for (s32 i = 0; i < point_count; ++i) {
                    if (work->points[i].x == origin_x &&
                        work->points[i].y == origin_y) {
                        continue;
                    }
                    if (work->points[i].x == goal_x &&
                        work->points[i].y == goal_y) {
                        continue;
                    }
                    if (seen != pick) {
                        ++seen;
                        continue;
                    }

                    engine->field_dd5 = 1;
                    engine->field_dd6 = static_cast<s8>(work->points[i].x);
                    engine->field_dd7 = static_cast<s8>(work->points[i].y);

                    if (Flag_CheckEventBit(0x648)) {
                        engine->field_db0 = static_cast<u16>(Random_Range(4) + 0x1C2);
                    } else if (Flag_CheckEventBit(0x6D2)) {
                        engine->field_db0 = static_cast<u16>(Random_Range(3) + 0x1C2);
                    } else {
                        engine->field_db0 = static_cast<u16>(Random_Range(2) + 0x1C2);
                    }
                    break;
                }
            }
        }
    }

reset_wall_types:
    for (s32 row = 1; row < engine->height - 1; ++row) {
        for (s32 col = 1; col < engine->width - 1; ++col) {
            MazeCell* const cell = MazeCellAt(engine, row, col);
            if (cell->state != 2) {
                cell->wall_kind = 0;
                continue;
            }
            u32 mask = 0;
            if (MazeCellAt(engine, row, col - 1)->state == 1) mask |= 1;
            if (MazeCellAt(engine, row, col + 1)->state == 1) mask |= 2;
            if (MazeCellAt(engine, row - 1, col)->state == 1) mask |= 4;
            if (MazeCellAt(engine, row + 1, col)->state == 1) mask |= 8;
            cell->wall_kind = maze_wall_kinds()[mask];
            cell->wall_style = maze_wall_styles()[mask];
        }
    }

    script_vm_func_002854ec(1);

place_models:
    {
        for (s32 type = 0; type < 5; ++type) {
            s32 count = 0;
            for (s32 row = 1; row < engine->height - 1; ++row) {
                for (s32 col = 1; col < engine->width - 1; ++col) {
                    const MazeCell* const cell = MazeCellAt(engine, row, col);
                    if ((cell->wall_kind >> 4) == type) {
                        ++count;
                    }
                }
            }
            work->type_count[type] = count;
        }

        s32 best_kind0 = 0;
        s32 best_kind1 = 0;
        s32 best_kind2 = 0;
        s32 best_kind3 = 0;
        s32 best_kind4 = 0;
        for (s32 row = 1; row < engine->height - 1; ++row) {
            for (s32 col = 1; col < engine->width - 1; ++col) {
                for (s32 angle_index = 0; angle_index < 8; ++angle_index) {
                    s32 counts[6] = {0, 0, 0, 0, 0, 0};
                    const f32 x = 250.0f + static_cast<f32>(col) * 500.0f;
                    const f32 y = 250.0f + static_cast<f32>(row) * 500.0f;
                    const f32 angle = 45.0f * static_cast<f32>(angle_index);

                    engine_func_002e294c(
                        static_cast<u32>(engine->width - 1), x, y, angle,
                        static_cast<f32>(col));

                    for (s32 r = 0; r < engine->height; ++r) {
                        for (s32 c = 0; c < engine->width; ++c) {
                            const MazeCell* const cell = MazeCellAt(engine, r, c);
                            if (cell->field_06 == 1) {
                                const u32 type = cell->wall_kind >> 4;
                                if (type < 6) {
                                    ++counts[type];
                                }
                            }
                        }
                    }

                    if (counts[0] > best_kind0) best_kind0 = counts[0];
                    if (counts[1] > best_kind1) best_kind1 = counts[1];
                    if (counts[2] > best_kind2) best_kind2 = counts[2];
                    if (counts[3] > best_kind3) best_kind3 = counts[3];
                    if (counts[4] > best_kind4) best_kind4 = counts[4];
                }
            }
        }

        work->type_count[0] = best_kind0;
        work->type_count[1] = best_kind1;
        work->type_count[2] = best_kind2;
        work->type_count[3] = best_kind3;
        work->type_count[4] = best_kind4;
        work->type_count[5] = 2;
        if (engine->carved > 0) {
            work->type_count[5] = engine->carved + 2;
        }

        char path[0x80];
        for (s32 type = 0; type < 6; ++type) {
            if (work->type_count[type] <= 0) {
                continue;
            }
            if (script_vm_func_002857e4() == 0) {
                UiText_Format(path, "map/mr01/mr01_%02d.bam", type + 1);
            } else {
                UiText_Format(path, "map/mr02/mr02_%02d.bam", type + 1);
            }

            u32 kind;
            if (type >= 1 && type <= 3) {
                kind = 0x38;
            } else {
                kind = 7;
            }
            void* const model = engine_func_0029bddc(path, kind);
            work->model[type] = static_cast<u32>(
                reinterpret_cast<std::uintptr_t>(model));

            engine_func_002a06c8(model, 1);

            const s32 count = work->type_count[type];
            if (count > 0) {
                work->instances[type][0] = model;
                for (s32 i = 1; i < count; ++i) {
                    void* const clone = engine_func_0028549c(model, 1);
                    work->instances[type][i] = clone;
                    engine_func_002a06c8(clone, 1);
                }
            }
        }
    }

    engine_func_002ce434();
    engine_func_00284c14(0);

    if (engine->field_dd5 != 0) {
        const s32 x = engine->field_dd6;
        const s32 y = engine->field_dd7;
        const f32 fx = 250.0f + static_cast<f32>(x * 125) * 4.0f;
        const f32 fy = 250.0f + static_cast<f32>(y * 125) * 4.0f;
        engine_func_002e0200(engine->field_db0, fx, 0.0f, fy);
        script_vm_func_00284aa8();
    }

    {
        const bool special = script_vm_func_002857e4() == 8;
        work->marker_count = 0;

        s32 attempts;
        s32 col_start;
        if (special) {
            attempts = retry;
            col_start = 2;
        } else {
            attempts = 0;
            col_start = 1;
        }

        do {
            for (s32 row = 1; row < engine->height - 1; row += 2) {
                for (s32 col = col_start; col < engine->width - 1; col += 2) {
                    const MazeCell* const cell = MazeCellAt(engine, row, col);
                    if (cell->field_02 == 1 || cell->field_03 == 1) {
                        continue;
                    }
                    if (cell->state != 2) {
                        continue;
                    }
                    if (Random_Range(0x64) >= 0x28) {
                        continue;
                    }

                    MazeMarker* const marker = &work->markers[work->marker_count];
                    marker->kind = 0x18;
                    marker->pad_01 = 0;
                    marker->x = static_cast<s16>(250.0f + static_cast<f32>(col) * 500.0f);
                    marker->pad_04 = 0;
                    marker->y = static_cast<s16>(250.0f + static_cast<f32>(row) * 500.0f);

                    bool duplicate = false;
                    for (s32 i = 0; i < work->marker_count; ++i) {
                        if (work->markers[i].x == marker->x &&
                            work->markers[i].y == marker->y) {
                            duplicate = true;
                            break;
                        }
                    }
                    if (duplicate) {
                        continue;
                    }

                    ++work->marker_count;
                    if (work->marker_count >= 0x10) {
                        goto markers_done;
                    }
                }
            }

            if (work->marker_count >= 5) {
                break;
            }
            ++attempts;
        } while (attempts < 3);
    }

markers_done:
    work->ready = 1;
}
