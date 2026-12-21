
void func_800bc0(double param_1,double param_2,undefined4 param_3,undefined4 param_4,
                undefined2 param_5,undefined2 param_6)

{
  int unaff_R14;
  undefined1 uStack0000000000000000;
  undefined4 uStack_1e;
  undefined2 uStack_1a;
  undefined2 uStack_18;
  undefined2 uStack_16;
  undefined2 uStack_14;
  undefined2 uStack_12;
  float fStack_10;
  float fStack_c;
  
  while( true ) {
    if (*(undefined1 **)(unaff_R14 + 0x10) < &uStack0000000000000000) break;
    func_0x00462c60();
  }
  uStack_1a = (undefined2)param_4;
  uStack_18 = (undefined2)((dword)param_4 >> 0x10);
  uStack_12 = 0;
  fStack_10 = (float)param_1;
  fStack_c = (float)param_2;
  uStack_1e = param_3;
  uStack_16 = param_5;
  uStack_14 = param_6;
  func_7fe100(8,&uStack_1e,0x16,0x16);
  return;
}

