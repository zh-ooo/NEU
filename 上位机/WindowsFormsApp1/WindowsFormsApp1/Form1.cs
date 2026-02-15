using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.IO.Ports;
using System.Linq;
using System.Reflection.Emit;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using System.Xml.Linq;

namespace WindowsFormsApp1
{
    
    public partial class Form1 : Form
    {
        bool isOpen = false;
        private List<byte> receiveBuffer = new List<byte>();        //接收缓冲区
        private UInt64 receiveCount = 0;

        //客户端标志位
        //0x02客户端开始搜索设备，搜索完成后标志位转为0x00
        byte FlagClient = 0x00;
        private bool isQuese = false;    //开关状态位  开始轮询数据
        byte DevAddress = 0x01; //设备地址
        byte QueseAddress;
        byte QueseLength;
        ushort data_part_length;//数据帧的个数 ,数据帧有几个byte

        //与下位机同步的状态数组
        byte[] DataBuffer = new byte[100];      //客户端中 映射与服务端相同的数据块

        public Form1()
        {
            InitializeComponent();
        }

        //计算CRC16函数
        private ushort ModebusCRC(byte[] dat, ushort len)
        {
            ushort val = 0xFFFF;
            ushort poly = 0xA001;

            for (int j = 0; j < len; j++)
            {
                val ^= dat[j];
                for (int i = 0; i < 8; i++)
                {
                    if ((val & 0x0001) == 1)
                    {
                        val = (ushort)((val >> 1) ^ poly);
                    }
                    else
                    {
                        val = (ushort)(val >> 1);
                    }
                }
            }
            return val;
        }

        //读寄存器地址
        private void ModbusRTU_ReadData(byte dev, ushort reg_address, ushort reg_length)
        {
            //创建byte数组
            int send_length = 8;
            byte[] s_data = new byte[send_length];

            s_data[0] = dev;        //从机地址

            s_data[1] = 0x01;        //功能编号      询问

            s_data[2] = (byte)((reg_address >> 8) & 0xff);        //数据地址 //低位
            s_data[3] = (byte)(reg_address & 0xff); //数据地址高位   ？？？？

            s_data[4] = (byte)((reg_length >> 8) & 0xff);
            s_data[5] = (byte)(reg_length & 0xff);
            //Array.Copy(dat, 0, s_data, 7, reg_length * 2);

            ushort crc = ModebusCRC(s_data, (ushort)(send_length - 2));

            s_data[6] = (byte)(crc & 0xff);        //CRC校验位 低八位
            s_data[7] = (byte)((crc >> 8) & 0xff);   //CRC校验位 高八位

            serialPort1.Write(s_data, 0, 8);
        }


        //写寄存器地址
        private void ModbusRTU_WriteData(byte dev, ushort reg_address, ushort reg_length, byte[] array)
        {
            //创建byte数组
            int send_length = 255;
            byte[] s_data = new byte[send_length];

            s_data[0] = dev;        //从机地址

            s_data[1] = 0x02;        //功能编号      询问

            s_data[2] = (byte)((reg_address >> 8) & 0xff);        //数据地址 //低位
            s_data[3] = (byte)(reg_address & 0xff); //数据地址高位   ？？？？

            s_data[4] = (byte)((reg_length >> 8) & 0xff);
            s_data[5] = (byte)(reg_length & 0xff);

            Array.Copy(array, 0, s_data, 6, reg_length);


            ushort crc = ModebusCRC(s_data, (ushort)(reg_length + 6));

            s_data[6 + reg_length] = (byte)(crc & 0xff);        //CRC校验位 低八位
            s_data[7 + reg_length] = (byte)((crc >> 8) & 0xff);   //CRC校验位 高八位

            serialPort1.Write(s_data, 0, 8 + reg_length);
        }


        private void Button1Callback(object sender, EventArgs e)
        {
            try {
                if (isOpen == false)
                {
                    serialPort1.PortName = this.comboBox_SerialSelect.Text;
                    serialPort1.Open();
                    button1.Text = "关闭端口";
                    isOpen = true;

                    MessageBox.Show("端口已打开");
                }
                else {
                    serialPort1.Close();
                    button1.Text = "打开端口"; 
                    isOpen = false;

                    MessageBox.Show("端口已关闭");
                }
            }
            catch (Exception ex)
            {
                MessageBox.Show(ex.Message);
                throw;
            }

        }

        private void Form1_Load(object sender, EventArgs e)
        {
            label1.Text = "Form_Initing";

            this.comboBox_SerialSelect.Items.Clear();

            string[] port_name = SerialPort.GetPortNames();

            foreach (string port in port_name)
            {
                this.comboBox_SerialSelect.Items.Add(port);
            }

            if (this.comboBox_SerialSelect.Items.Count > 0)
            {
                this.comboBox_SerialSelect.SelectedIndex = 0;
            }
            else {
                this.comboBox_SerialSelect.SelectedIndex = -1;
                this.comboBox_SerialSelect.Text = null;
            }

            serialPort1.BaudRate = 115200;
            serialPort1.Parity = Parity.None;//无校验
            serialPort1.DataBits = 8;   //8位数据位
            serialPort1.StopBits = StopBits.One;//停止位为1

        }

        //连接设备
        private void button_SendData_Click(object sender, EventArgs e)
        {
            ////创建byte数组
            //int send_length = 8;
            //byte[] s_data = new byte[send_length];

            //s_data[0] = 0x01;
            //s_data[1] = 0x02;
            //s_data[2] = 0x03;
            //s_data[3] = 0x04;
            //s_data[4] = 0x05;
            //s_data[5] = 0x06;
            //s_data[6] = 0x07;
            //s_data[7] = 0x08;

            //serialPort1.Write(s_data, 0, send_length);

            //DevAddress++;

            //连接设备使用
            DevAddress = 0x02;
            QueseLength = 0x01;
            ModbusRTU_ReadData(DevAddress, QueseAddress, QueseLength);



        }

        private void Flush_Data()
        {
            if (FlagClient == 0x02)   //进入搜索状态
            {
                //richTextBox_OnlineDev.AppendText("0x" + DataBuffer[0].ToString("X2") + "\n"); //添加ID
                //comboBoxDevNum.Items.Add("0x" + DataBuffer[0].ToString("X2") + "\n");//添加到列表
            }
            else
            {
                if (DataBuffer[1] == 0x0A)
                {
                    //自动模式
                    label20.Text = "自动";
                }
                else if (DataBuffer[1] == 0x0B)
                {
                    //手动模式
                    label20.Text = "手动";
                }
                else
                {
                    //错误
                    label20.Text = "错误";
                }



                //SV
                string str = "kg";
                label19.Text = DataBuffer[2].ToString() + str;

                //加水还是排水
                if (DataBuffer[4] == 0x0A)
                {
                    //加水
                    label24.Text = "加水";
                }
                else if (DataBuffer[4] == 0x0B)
                {
                    //排水
                    label24.Text = "内排";
                }
                else if (DataBuffer[4] == 0x0C)
                {
                    //排水
                    label24.Text = "外排";
                }
                else if (DataBuffer[4] == 0x0D)
                {
                    //保持水位
                    label24.Text = "保持";
                }
                else
                {
                    //错误
                    label24.Text = "错误";
                }

                //有水还是无水
                if (DataBuffer[5] == 0x0A)
                {
                    //有水
                    label25.Text = "有水";
                }
                else if (DataBuffer[5] == 0x0B)
                {
                    //无水
                    label25.Text = "无水";
                }
                else
                {
                    //错误
                    label25.Text = "错误";
                }


                //实际称量值 （uint16_t）
                ushort real_measure;
                float real_value;

                real_measure = (ushort)(DataBuffer[6] << 8 | DataBuffer[7]);

                real_value = (float)real_measure / 100.0f;
                label21.Text = real_value.ToString();

                //guna2CircleProgressBar1.Value = (int)real_value;


                //量程
                if (DataBuffer[8] == 0x10)//50kg
                {
                    //自动模式
                    label18.Text = "50kg";
                }
                else if (DataBuffer[8] == 0x11) //80kg
                {
                    //手动模式
                    label18.Text = "80kg";
                }
                else if (DataBuffer[8] == 0x12) //100kg
                {
                    //手动模式
                    label18.Text = "100kg";
                }
                else
                {
                    //错误
                    label18.Text = "错误";
                }


            }

        }

        public void receiveDataParse(byte[] receive_buf, ulong len)
        {  //状态机处理数据
            int r_state = 0;
            //提取CRC数据
            ushort CRC_receive, CRC_cal;

            try
            {
                //有时候程序溢出 算数运输溢出！！！！！！！！！！！！！！！！！！！！！
                CRC_receive = ((ushort)((ushort)receive_buf[len - 1] << 8 | (ushort)receive_buf[len - 2]));

                //接收到数据后先计算CRC值
                CRC_cal = ModebusCRC(receive_buf, (ushort)(len - 2));

                if (CRC_receive == CRC_cal)
                { //若CRC正确 执行请求操作 
                    label7.Text = "Correct";
                    switch (r_state)
                    {
                        case 0:
                            {
                                if (receive_buf[0] == DevAddress)
                                {//此次通信的从机地址 
                                    DataBuffer[0] = DevAddress;//设备号

                                    label4.Text = receive_buf[0].ToString();

                                    //timer2.Stop();      //结束握手
                                    //label22.Text = "设备已连接";
                                    goto case 1;
                                }
                                break;
                            }

                        case 1:
                            {   //判断功能码
                                label8.Text = receive_buf[1].ToString();
                                /*功能码
                                0x01	读输出线圈
                                0x02	读输入线圈
                                0x03	读保持寄存器
                                0x04	读输入寄存器
                                0x05	写单个线圈
                                0x06	写单个寄存器
                                0x0f	写多个线圈你
                                0x10	写多个寄存器*/
                                if (receive_buf[1] == 0x01)
                                { //读输出线圈
                                    goto case 2;
                                }
                                else if (receive_buf[1] == 0x02)
                                {//写入数据后，来自服务器端的反馈
                                    goto case 4;
                                }
                                else if (receive_buf[1] == 0x03)
                                {//读保持寄存器
                                    goto case 2;
                                }
                                else if (receive_buf[1] == 0x04)
                                {//读输入寄存器

                                }
                                else if (receive_buf[1] == 0x05)
                                { //写单个线圈

                                }
                                else if (receive_buf[1] == 0x06)
                                { //写单个寄存器

                                }
                                else if (receive_buf[1] == 0x0f)
                                {  //写多个线圈

                                }
                                else if (receive_buf[1] == 0x10)
                                {//写多个寄存器

                                }
                                break;
                            }
                        case 2:
                            {    //对应功能码0x01读数据

                                data_part_length = (ushort)(1 * (UInt16)receive_buf[2]);

                                label10.Text = data_part_length.ToString();     //数据个数
                                if (receive_buf[1] == 0x01)
                                {//读输出线圈
                                    goto case 3;
                                }
                                else if (receive_buf[1] == 0x03)
                                {//读保持寄存器
                                    goto case 5;
                                }
                                break;
                            }

                        case 3:
                            {   //到这步应该把接收到的存入相应的数组中
                                string str1 = "+";
                               // label12.Text = receive_buf[3].ToString() + str1 + receive_buf[4].ToString() + str1 + receive_buf[5].ToString();       //数据

                                //从内存空间拷到byte数组
                                Array.Copy(receive_buf, 3, DataBuffer, QueseAddress, data_part_length);

                                //debug
                                label23.Text = DataBuffer[0].ToString() + str1 + DataBuffer[1].ToString() + str1 + DataBuffer[2].ToString() + str1 + DataBuffer[3].ToString() + str1 + DataBuffer[4].ToString() + str1 + DataBuffer[5].ToString() + str1 + DataBuffer[6].ToString() + str1 + DataBuffer[7].ToString() + str1 + DataBuffer[8].ToString();




                                Flush_Data();
                                //解析完数据后刷新数据
                                break;
                            }
                        case 4:                                                 //校验
                            {
                                if (receive_buf[3] == 0x01) //数据写入成功
                                {
                                    MessageBox.Show("数据写入成功");
                                }
                                else
                                {
                                    MessageBox.Show("数据写入失败");
                                }
                                break;
                            }
                        case 5://读保持寄存器 功能码 0x03
                            {   //两个byte数据

                                break;
                            }

                        default: break;
                    }
                }
                else
                {//CRC校验错误 
                    label7.Text = "crc is faulty";
                    //请求重新发送数据
                }
            }
            catch (System.OverflowException e)
            {
                //throw e;
                Console.WriteLine("发生异常：" + e.Message);
            }
        }

        private void serialPort1_DataReceived(object sender, SerialDataReceivedEventArgs e)
        {
            byte[] dataTemp = new byte[serialPort1.BytesToRead];
            serialPort1.Read(dataTemp,0,dataTemp.Length);
            receiveBuffer.AddRange(dataTemp);

            receiveCount += (UInt64)dataTemp.Length;

            receiveDataParse(dataTemp,(ulong)dataTemp.Length);


            //richTextBox_Receive.AppendText(dataTemp.Length.ToString()); //接收到多少字节的数据

            //string dataReceive = serialPort1.ReadExisting();
            //richTextBox_Receive.AppendText(dataReceive);
        }

        //向下位机轮询数据
        private void button_dataQuese_Click(object sender, EventArgs e)
        {
            if (isQuese == false)
            {
                isQuese = true;
                timer1.Start();
            }
            else {
                isQuese = false;
                timer1.Stop();
            }

        }
        //连上一个函数
        private void timer1_Tick(object sender, EventArgs e)
        {
            QueseAddress = 0x00;
            QueseLength = 0x09;
            DevAddress = 0x02;
            ModbusRTU_ReadData(DevAddress, QueseAddress, QueseLength);   //询问设备模式状态 手动/自动
        }

        private void label5_Click(object sender, EventArgs e)
        {

        }

        private void label20_Click(object sender, EventArgs e)
        {

        }

        private void label24_Click(object sender, EventArgs e)
        {

        }

        private void label25_Click(object sender, EventArgs e)
        {

        }
    }
}
