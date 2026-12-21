
void func_b64960(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  int *piVar1;
  int unaff_RDX;
  int unaff_R14;
  undefined1 uStack0000000000000000;
  undefined1 uStack0000000000000008;
  undefined8 in_stack_00000010;
  undefined8 in_stack_00000018;
  undefined8 in_stack_00000020;
  undefined1 auStack_30 [40];
  
  _uStack0000000000000008 = param_1;
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    in_stack_00000010 = param_2;
    in_stack_00000018 = param_3;
    in_stack_00000020 = param_4;
    func_0x00462bc0();
    param_3 = in_stack_00000018;
    param_2 = in_stack_00000010;
    param_4 = in_stack_00000020;
  }
  piVar1 = *(int **)(unaff_R14 + 0x20);
  if ((piVar1 != (int *)0x0) && ((undefined1 *)*piVar1 == &uStack0000000000000008)) {
    *piVar1 = (int)auStack_30;
  }
  func_a2cd20(*(undefined8 *)(unaff_RDX + 8),_uStack0000000000000008,param_2,param_3,param_4);
  return;
}

