case(remaining)
6'd0: begin origin=0;step=1;weight=0;kind=0;end
6'd1: begin origin=130;step=7;weight=1;kind=1;end
6'd2: begin origin=452;step=7;weight=2;kind=1;end
6'd3: begin origin=774;step=17;weight=3;kind=2;end
6'd4: begin origin=944;step=7;weight=3;kind=1;end
6'd5: begin origin=1266;step=22;weight=4;kind=2;end
6'd6: begin origin=1486;step=27;weight=5;kind=2;end
6'd7: begin origin=1756;step=1;weight=6;kind=3;end
6'd8: begin origin=1757;step=7;weight=4;kind=1;end
6'd9: begin origin=2079;step=27;weight=5;kind=2;end
6'd10: begin origin=2349;step=32;weight=6;kind=2;end
6'd11: begin origin=2669;step=1;weight=7;kind=3;end
6'd12: begin origin=2670;step=37;weight=7;kind=2;end
6'd13: begin origin=3040;step=1;weight=8;kind=3;end
6'd14: begin origin=3041;step=1;weight=9;kind=3;end
6'd16: begin origin=3042;step=7;weight=5;kind=1;end
6'd17: begin origin=3364;step=32;weight=6;kind=2;end
6'd18: begin origin=3684;step=37;weight=7;kind=2;end
6'd19: begin origin=4054;step=1;weight=8;kind=3;end
6'd20: begin origin=4055;step=42;weight=8;kind=2;end
6'd21: begin origin=4475;step=1;weight=9;kind=3;end
6'd22: begin origin=4476;step=1;weight=10;kind=3;end
6'd24: begin origin=4477;step=47;weight=9;kind=2;end
6'd25: begin origin=4947;step=1;weight=10;kind=3;end
6'd26: begin origin=4948;step=1;weight=11;kind=3;end
6'd28: begin origin=4949;step=1;weight=12;kind=3;end
6'd32: begin origin=4950;step=7;weight=6;kind=1;end
6'd33: begin origin=5272;step=37;weight=7;kind=2;end
6'd34: begin origin=5642;step=42;weight=8;kind=2;end
6'd35: begin origin=6062;step=1;weight=9;kind=3;end
6'd36: begin origin=6063;step=47;weight=9;kind=2;end
6'd37: begin origin=6533;step=1;weight=10;kind=3;end
6'd38: begin origin=6534;step=1;weight=11;kind=3;end
6'd40: begin origin=6535;step=52;weight=10;kind=2;end
6'd41: begin origin=7055;step=1;weight=11;kind=3;end
6'd42: begin origin=7056;step=1;weight=12;kind=3;end
6'd44: begin origin=7057;step=1;weight=13;kind=3;end
6'd48: begin origin=7058;step=57;weight=11;kind=2;end
6'd49: begin origin=7628;step=1;weight=12;kind=3;end
6'd50: begin origin=7629;step=1;weight=13;kind=3;end
6'd52: begin origin=7630;step=1;weight=14;kind=3;end
6'd56: begin origin=7631;step=1;weight=15;kind=3;end
default: begin origin=0;step=0;weight=0;kind=0;end
endcase
case(lowrank)
8'd0: basic=0;
8'd1: basic=11;
8'd2: basic=12;
8'd3: basic=10;
8'd4: basic=5;
8'd5: basic=3;
8'd6: basic=4;
8'd7: basic=7;
8'd8: basic=23;
8'd9: basic=2;
8'd10: basic=26;
8'd11: basic=24;
8'd12: basic=25;
8'd13: basic=18;
8'd14: basic=20;
8'd15: basic=18;
8'd16: basic=15;
8'd17: basic=18;
8'd18: basic=15;
8'd19: basic=9;
8'd20: basic=16;
8'd21: basic=19;
8'd22: basic=16;
8'd23: basic=10;
8'd24: basic=8;
8'd25: basic=22;
8'd26: basic=23;
8'd27: basic=20;
8'd28: basic=15;
8'd29: basic=13;
8'd30: basic=14;
8'd31: basic=35;
8'd32: basic=39;
8'd33: basic=35;
8'd34: basic=30;
8'd35: basic=27;
8'd36: basic=29;
8'd37: basic=34;
8'd38: basic=15;
8'd39: basic=18;
8'd40: basic=16;
8'd41: basic=10;
8'd42: basic=7;
8'd43: basic=8;
8'd44: basic=13;
8'd45: basic=27;
default: basic=0;endcase
case({pos,num})
6'd0: inc=0;
6'd1: inc=0;
6'd2: inc=0;
6'd4: inc=1;
6'd5: inc=0;
6'd6: inc=0;
6'd8: inc=2;
6'd9: inc=1;
6'd10: inc=0;
6'd12: inc=3;
6'd13: inc=3;
6'd14: inc=1;
6'd16: inc=4;
6'd17: inc=6;
6'd18: inc=4;
6'd20: inc=5;
6'd21: inc=10;
6'd22: inc=10;
6'd24: inc=6;
6'd25: inc=15;
6'd26: inc=20;
6'd28: inc=7;
6'd29: inc=21;
6'd30: inc=35;
6'd32: inc=8;
6'd33: inc=28;
6'd34: inc=56;
default: inc=0;endcase
