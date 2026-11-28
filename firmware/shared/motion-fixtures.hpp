#pragma once
namespace qwp {
struct ExpectedCheckpoint {std::uint64_t time;double angle,velocity,duty,truth,integral;};
struct ExpectedMotionCase {const char* name;int direction;double load,backlash;int noise;bool stall,lease_loss,feedback_loss,missed,overspeed;const char* action;const char* state;const char* terminal;std::uint64_t end_time;double mean_speed,ripple,position_error,max_duty,coast;unsigned saturated;const ExpectedCheckpoint* checkpoints;std::size_t checkpoint_count;const char* faults;};
inline const ExpectedCheckpoint checkpoints_0[]={
{100000ULL,0.0,0.0,-0.02412,0.0,0.00252},
{500000ULL,4.63333333,23.33333333,-0.12185333,4.62551082,0.09225333},
{1000000ULL,19.2,29.16666667,-0.13,19.20621307,0.12},
{1500000ULL,34.2,30.0,-0.12,34.20775033,0.12},
{2000000ULL,49.2,30.0,-0.12,49.20666096,0.12},
{5000000ULL,139.2,30.0,-0.12,139.2067,0.12},
{10000000ULL,289.2,30.0,-0.12,289.2067,0.12},
};
inline const ExpectedCheckpoint checkpoints_1[]={
{100000ULL,0.0,0.0,0.02412,0.0,-0.00252},
{500000ULL,-4.63333333,-23.33333333,0.12185333,-4.62551082,-0.09225333},
{1000000ULL,-19.2,-29.16666667,0.13,-19.20621307,-0.12},
{1500000ULL,-34.2,-30.0,0.12,-34.20775033,-0.12},
{2000000ULL,-49.2,-30.0,0.12,-49.20666096,-0.12},
{5000000ULL,-139.2,-30.0,0.12,-139.2067,-0.12},
{10000000ULL,-289.2,-30.0,0.12,-289.2067,-0.12},
};
inline const ExpectedCheckpoint checkpoints_2[]={
{100000ULL,0.0,0.0,-0.02412,0.0,0.00252},
{500000ULL,4.63333333,23.33333333,-0.12185333,4.62551082,0.09225333},
{1000000ULL,19.2,29.16666667,-0.13,19.19819975,0.12},
{1500000ULL,30.65,29.16666667,-0.41333333,30.64639566,0.40333333},
{2000000ULL,45.45,29.16666667,-0.43,45.45700657,0.42},
{5000000ULL,135.45,30.0,-0.42,135.4567,0.42},
{10000000ULL,285.45,30.0,-0.42,285.4567,0.42},
};
inline const ExpectedCheckpoint checkpoints_3[]={
{100000ULL,0.0,0.0,-0.02412,0.0,0.00252},
{500000ULL,4.63333333,23.33333333,-0.12185333,4.62551082,0.09225333},
{1000000ULL,19.18333333,28.33333333,-0.14033333,19.18433054,0.12033333},
{1500000ULL,19.7,6.66666667,-0.79066667,19.69347487,0.51066667},
{2000000ULL,23.61666667,8.33333333,-0.79733333,23.62293601,0.53733333},
{5000000ULL,48.41666667,8.33333333,-0.79733333,48.41895388,0.53733333},
{10000000ULL,89.75,8.33333333,-0.79733333,89.74552639,0.53733333},
};
inline const ExpectedCheckpoint checkpoints_4[]={
{100000ULL,0.0,0.0,-0.02412,0.0,0.00252},
{500000ULL,4.63333333,23.33333333,-0.12185333,4.12551082,0.09225333},
{1000000ULL,19.2,29.16666667,-0.13,18.70621307,0.12},
{1500000ULL,34.2,30.0,-0.12,33.70775033,0.12},
{2000000ULL,49.2,30.0,-0.12,48.70666096,0.12},
{5000000ULL,139.2,30.0,-0.12,138.7067,0.12},
{10000000ULL,289.2,30.0,-0.12,288.7067,0.12},
};
inline const ExpectedCheckpoint checkpoints_5[]={
{100000ULL,0.0,0.0,0.02412,0.0,-0.00252},
{500000ULL,-4.63333333,-23.33333333,0.12185333,-4.12551082,-0.09225333},
{1000000ULL,-19.2,-29.16666667,0.13,-18.70621307,-0.12},
{1500000ULL,-34.2,-30.0,0.12,-33.70775033,-0.12},
{2000000ULL,-49.2,-30.0,0.12,-48.70666096,-0.12},
{5000000ULL,-139.2,-30.0,0.12,-138.7067,-0.12},
{10000000ULL,-289.2,-30.0,0.12,-288.7067,-0.12},
};
inline const ExpectedCheckpoint checkpoints_6[]={
{100000ULL,0.0,0.0,-0.02412,0.0,0.00252},
{500000ULL,4.63333333,23.33333333,-0.12185333,4.62551082,0.09225333},
{1000000ULL,19.6,49.16666667,0.118,19.20621307,0.112},
{1500000ULL,25.83333333,17.5,0.0,26.07568122,0.0},
{2000000ULL,25.98333333,-40.83333333,0.0,26.19876173,0.0},
};
inline const ExpectedCheckpoint checkpoints_7[]={
{100000ULL,0.0,0.0,-0.02412,0.0,0.00252},
{500000ULL,4.63333333,23.33333333,-0.12185333,4.62551082,0.09225333},
{1000000ULL,19.05,21.66666667,-0.223,19.05594556,0.123},
{1500000ULL,19.05,0.0,-0.798,19.05594556,0.438},
{2000000ULL,19.05,0.0,0.0,19.05594556,0.0},
};
inline const ExpectedCheckpoint checkpoints_8[]={
{100000ULL,0.0,0.0,-0.02412,0.0,0.00252},
{500000ULL,4.63333333,23.33333333,-0.12185333,4.62551082,0.09225333},
{1000000ULL,19.2,29.16666667,-0.13,19.20621307,0.12},
{1500000ULL,34.2,30.0,0.0,34.20775033,0.0},
{2000000ULL,37.75,0.0,0.0,37.7528714,0.0},
};
inline const ExpectedCheckpoint checkpoints_9[]={
{100000ULL,0.0,0.0,-0.02412,0.0,0.00252},
{500000ULL,4.63333333,23.33333333,-0.12185333,4.62551082,0.09225333},
{1000000ULL,19.2,29.16666667,-0.13,19.20621307,0.12},
{1500000ULL,NAN,NAN,0.0,34.20775033,0.0},
{2000000ULL,NAN,0.0,0.0,37.7528714,0.0},
};
inline const ExpectedCheckpoint checkpoints_10[]={
{100000ULL,0.0,0.0,-0.02412,0.0,0.00252},
{500000ULL,4.63333333,23.33333333,-0.12185333,4.62551082,0.09225333},
{1000000ULL,19.2,29.16666667,-0.13,19.20621307,0.12},
{1500000ULL,34.2,30.0,-0.12,34.20775033,0.12},
{2000000ULL,42.11666667,1.66666667,0.0,42.1118514,0.0},
};
inline const ExpectedCheckpoint checkpoints_11[]={
{100000ULL,0.0,0.0,-0.02412,0.0,0.00252},
{500000ULL,4.63333333,23.33333333,-0.12185333,4.62551082,0.09225333},
{1000000ULL,19.2,29.16666667,-0.13,19.20621307,0.12},
{1500000ULL,NAN,NAN,0.0,34.20775033,0.0},
{2000000ULL,NAN,NAN,0.0,37.7528714,0.0},
};
inline const ExpectedCheckpoint checkpoints_12[]={
{100000ULL,0.0,0.0,-0.02412,0.0,0.00252},
{500000ULL,4.63333333,23.33333333,-0.12185333,4.62551082,0.09225333},
{1000000ULL,19.2,29.16666667,-0.13,19.20621307,0.12},
};
inline const ExpectedCheckpoint checkpoints_13[]={
{100000ULL,0.0,0.0,-0.02412,0.0,0.00252},
{500000ULL,4.63333333,23.33333333,-0.12185333,4.62551082,0.09225333},
{1000000ULL,19.2,29.16666667,-0.13,19.20621307,0.12},
{1500000ULL,36.51666667,145.83333333,0.0,36.50942455,0.0},
{2000000ULL,93.31666667,8.33333333,0.0,93.31316416,0.0},
};
inline const ExpectedMotionCase motion_cases[]={
{"forward",1,0,0,0,false,false,false,false,false,"","STOPPED","COMPLETED",38535000ULL,30.0,0.0,-0.06666667,0.14422667,0.00217543,0,checkpoints_0,sizeof(checkpoints_0)/sizeof(ExpectedCheckpoint),""},
{"reverse",-1,0,0,0,false,false,false,false,false,"","STOPPED","COMPLETED",38535000ULL,-30.0,0.0,0.06666667,0.14422667,-0.00217543,0,checkpoints_1,sizeof(checkpoints_1)/sizeof(ExpectedCheckpoint),""},
{"load",1,0.3,0,0,false,false,false,false,false,"","STOPPED","COMPLETED",38660000ULL,30.0,0.0,-0.06666667,0.43,-73.92024749,0,checkpoints_2,sizeof(checkpoints_2)/sizeof(ExpectedCheckpoint),""},
{"saturation",1,0.75,0,0,false,false,false,false,false,"","FAULT","FAULT",45075000ULL,8.26547044,0.83333333,-700.35,0.8,-191.73722998,737,checkpoints_3,sizeof(checkpoints_3)/sizeof(ExpectedCheckpoint),"MOTION_DURATION"},
{"backlash",1,0,1,0,false,false,false,false,false,"","STOPPED","COMPLETED",38535000ULL,30.0,0.0,-0.06666667,0.14422667,0.00217543,0,checkpoints_4,sizeof(checkpoints_4)/sizeof(ExpectedCheckpoint),""},
{"reverse-backlash",-1,0,1,0,false,false,false,false,false,"","STOPPED","COMPLETED",38535000ULL,-30.0,0.0,0.06666667,0.14422667,-0.00217543,0,checkpoints_5,sizeof(checkpoints_5)/sizeof(ExpectedCheckpoint),""},
{"noise",1,0,0,40,false,false,false,false,false,"","FAULT","FAULT",1040000ULL,NAN,NAN,-1059.36666667,0.774,5.77652104,0,checkpoints_6,sizeof(checkpoints_6)/sizeof(ExpectedCheckpoint),"OVERSPEED"},
{"stall",1,0,0,0,true,false,false,false,false,"","FAULT","FAULT",1595000ULL,NAN,NAN,-1060.95,0.798,0.0,0,checkpoints_7,sizeof(checkpoints_7)/sizeof(ExpectedCheckpoint),"STALL"},
{"stop",1,0,0,0,false,false,false,false,false,"STOP","STOPPED","CANCELLED",1500000ULL,NAN,NAN,-1045.8,0.14422667,3.60008411,0,checkpoints_8,sizeof(checkpoints_8)/sizeof(ExpectedCheckpoint),""},
{"reset",1,0,0,0,false,false,false,false,false,"HELLO","DISARMED","",1500000ULL,NAN,NAN,NAN,0.14422667,3.60008411,0,checkpoints_9,sizeof(checkpoints_9)/sizeof(ExpectedCheckpoint),""},
{"lease",1,0,0,0,false,true,false,false,false,"","FAULT","FAULT",1650000ULL,NAN,NAN,-1041.3,0.14422667,3.59985595,0,checkpoints_10,sizeof(checkpoints_10)/sizeof(ExpectedCheckpoint),"LEASE_EXPIRED"},
{"feedback",1,0,0,0,false,false,true,false,false,"","FAULT","FAULT",1500000ULL,NAN,NAN,NAN,0.14422667,3.60008411,0,checkpoints_11,sizeof(checkpoints_11)/sizeof(ExpectedCheckpoint),"FEEDBACK"},
{"missed-tick",1,0,0,0,false,false,false,true,false,"","FAULT","",1530000ULL,NAN,NAN,-1045.95,0.14422667,3.6001245,0,checkpoints_12,sizeof(checkpoints_12)/sizeof(ExpectedCheckpoint),"SIMULATION_NUMERICAL"},
{"overspeed",1,0,0,0,false,false,false,false,true,"","FAULT","FAULT",1500000ULL,NAN,NAN,-1043.48333333,0.14422667,57.68441647,0,checkpoints_13,sizeof(checkpoints_13)/sizeof(ExpectedCheckpoint),"OVERSPEED"},
};
} // namespace qwp
