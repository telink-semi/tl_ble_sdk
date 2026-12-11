/********************************************************************************************************
 * @file    uart.c
 *
 * @brief   This is the source file for tl523x
 *
 * @author  Driver Group
 * @date    2026
 *
 * @par     Copyright (c) 2026, Telink Semiconductor (Shanghai) Co., Ltd. ("TELINK")
 *
 *          Licensed under the Apache License, Version 2.0 (the "License");
 *          you may not use this file except in compliance with the License.
 *          You may obtain a copy of the License at
 *
 *              http://www.apache.org/licenses/LICENSE-2.0
 *
 *          Unless required by applicable law or agreed to in writing, software
 *          distributed under the License is distributed on an "AS IS" BASIS,
 *          WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *          See the License for the specific language governing permissions and
 *          limitations under the License.
 *
 *******************************************************************************************************/
#include "uart.h"
#include "clock.h"
#include "gpio.h"
#include "compiler.h"

/**
 * @brief use this index to cycle the four register of uart. this index should be reset to 0,when send data after system wakeup.
 * 
 */
unsigned char uart_TxIndex[2] = {0};

/**
 * @brief use this index to cycle the four register of uart. this index should be reset to 0,when send data after system wakeup.
 * 
 */
unsigned char uart_RxIndex[2] = {0};

/**
 * @brief This channel is used to send data by DMA method. the channel number will be allocated before uart dma tx function is called, and the channel number will be stored in this variable.
 * 
 */
static unsigned char uart_dma_tx_chn[2];

/**
 * @brief This channel is used to receive data by DMA method. the channel number will be allocated before uart dma rx function is called, and the channel number will be stored in this variable.
 * 
 */
static unsigned char uart_dma_rx_chn[2];

/**
 * @brief     This function is used to look for the prime.if the prime is fined,it will
 *               return 1, or return 0.
 * @param[in] the value to judge
 * @return    none
 */
static unsigned char IsPrime(unsigned int n)
{
    unsigned int i = 5;
    if(n <= 3){
        return 1; //although n is prime, but the bwpc must be larger than 2.
    }
    else if((n %2 == 0) || (n % 3 == 0)){
        return 0;
    }
    else{
        for(i=5;i*i<n;i+=6){
            if((n % i == 0)||(n %(i+2))==0){
                return 0;
            }
        }
        return 1;
    }
}

/**
 * @brief          This function serves to calculate the best bwpc(bit width) .i.e reg0x96
 * @param[in]     baut_rate:The value of the baut rate to set.
 * @param[in]     tmp_sysclk:The system clock
 *                algorithm: BaudRate*(div+1)*(bwpc+1)=system clock
 *                simplify the expression: div*bwpc =  constant(z)
 *                bwpc range from 3 to 15.so loop and
 *                get the minimum one decimal point
 * @return         the position of getting the minimum value
 */
static unsigned char g_bwpc = 0;
static unsigned int  g_uart_div = 0;
static void GetBetterBwpc(unsigned int baut_rate,unsigned int  tmp_sysclk )
{
    unsigned char i = 0, j= 0;
    unsigned int primeInt = 0;
    unsigned char primeDec = 0;
    unsigned int D_intdec[13],D_int[13];
    unsigned char D_dec[13];

    primeInt = tmp_sysclk/baut_rate;
    primeDec = 10*tmp_sysclk/baut_rate - 10*primeInt;
    /************************************************************
     * calculate the primeInt and check whether primeInt is prime.
     */
    if(IsPrime(primeInt)){ // primeInt is prime
        primeInt += 1;  //+1 must be not prime. and primeInt must be larger than 2.
    }
    else{
        if(primeDec > 5){ // >5
            primeInt += 1;
            if(IsPrime(primeInt)){
                primeInt -= 1;
            }
        }
    }
    /*******************************************
     * get the best division value and bit width
     */
    for(i=3;i<=15;i++){
        D_intdec[i-3] = (10*primeInt)/(i+1);////get the LSB
        D_dec[i-3] = D_intdec[i-3] - 10*(D_intdec[i-3]/10);///get the decimal section
        D_int[i-3] = D_intdec[i-3]/10;///get the integer section
    }

    //find the max and min one decimation point
    unsigned char position_min = 0,position_max = 0;
    unsigned int min = 0xffffffff,max = 0x00;
    for(j=0;j<13;j++){
        if((D_dec[j] <= min)&&(D_int[j] != 0x01)){
            min = D_dec[j];
            position_min = j;
        }
        if(D_dec[j]>=max){
            max = D_dec[j];
            position_max = j;
        }
    }

    if((D_dec[position_min]<5) && (D_dec[position_max]>=5)){
        if(D_dec[position_min]<(10-D_dec[position_max])){
            g_bwpc = position_min + 3;
            g_uart_div = D_int[position_min]-1;
        }
        else{
            g_bwpc = position_max + 3;
            g_uart_div = D_int[position_max];
        }
    }
    else if((D_dec[position_min]<5) && (D_dec[position_max]<5)){
        g_bwpc = position_min + 3;
        g_uart_div = D_int[position_min] - 1;
    }
    else{
        g_bwpc = position_max + 3;
        g_uart_div = D_int[position_max];
    }
}

/**
 * @brief      This function initializes the UART module.
 * @param[in]  uart_num    - UART0, UART1.
 * @param[in]  g_uart_div  -  uart clock divider.
 * @param[in]  g_bwpc      -  bitwidth, should be set to larger than.
 *
 *                     sys_clk      baud rate   g_uart_div         g_bwpc
 *
 *                      16Mhz        9600          118                13
 *                                   19200         118                6
 *                                   115200         9                 13
 *
 *                      24Mhz        9600          249                9
 *                                   19200         124                9
 *                                   115200        12                 15
 *
 *                      32Mhz        9600          235                13
 *                                   19200         235                6
 *                                   115200        17                 13
 *
 *                      48Mhz        9600          499                9
 *                                   19200         249                9
 *                                   115200        25                 15
 *
 * @param[in]  Parity      - selected parity type for UART interface.
 * @param[in]  StopBit     - selected length of stop bit for UART interface.
 * @return     none
 */
void uart_init(uart_num_e uart_num,unsigned short uart_div, unsigned char bwpc, UART_ParityTypeDef Parity, UART_StopBitTypeDef StopBit)
{
    //GetBetterBwpc(BaudRate); //get the best bwpc and uart_div
    reg_uart_ctrl0(uart_num) = ((reg_uart_ctrl0(uart_num) & (~FLD_UART_BPWC))| bwpc);//set bwpc
    reg_uart_clk_div(uart_num) = (uart_div | FLD_UART_CLK_DIV_EN); //set div_clock
    reg_uart_rx_timeout0(uart_num) = (bwpc+1) * 12; //one byte includes 12 bits at most
    reg_uart_rx_timeout1(uart_num) =((reg_uart_rx_timeout1(uart_num) & (~FLD_UART_TIMEOUT_MUL))| UART_BW_MUL2);//if over 2*(tmp_bwpc+1),one transaction end.

    //parity config
    if (Parity) {
        reg_uart_ctrl1(uart_num)  |= FLD_UART_CTRL1_PARITY_EN; //enable parity function
        if (PARITY_EVEN == Parity) {
            reg_uart_ctrl1(uart_num)  &= (~FLD_UART_CTRL1_PARITY_POLARITY); //enable even parity
        }
        else if (PARITY_ODD == Parity) {
            reg_uart_ctrl1(uart_num)  |= FLD_UART_CTRL1_PARITY_POLARITY; //enable odd parity
        }
    }
    else {
        reg_uart_ctrl1(uart_num)  &= (~FLD_UART_CTRL1_PARITY_EN); //disable parity function
    }

    //stop bit config
    reg_uart_ctrl1(uart_num) = ((reg_uart_ctrl1(uart_num) & (~FLD_UART_CTRL1_STOP_BIT)) | StopBit);
}

/**
 * @brief      This function initializes the UART module.
 * @param[in]  uart_num    - UART0, UART1.
 * @param[in]  Baudrate      - uart baud rate
 * @param[in]  System_clock - clock of system
 * @param[in]  Parity          - selected parity type for UART interface
 * @param[in]  StopBit         - selected length of stop bit for UART interface
 * @return     none
 */
void uart_init_baudrate(uart_num_e uart_num,unsigned int Baudrate,unsigned int System_clock , UART_ParityTypeDef Parity, UART_StopBitTypeDef StopBit)
{
    GetBetterBwpc(Baudrate,System_clock); //get the best bwpc and uart_div
    reg_uart_ctrl0(uart_num) = ((reg_uart_ctrl0(uart_num) & (~FLD_UART_BPWC))| g_bwpc); //set bwpc
    reg_uart_clk_div(uart_num) = (g_uart_div | FLD_UART_CLK_DIV_EN); //set div_clock
    reg_uart_rx_timeout0(uart_num) = (g_bwpc+1) * 12; //one byte includes 12 bits at most

    reg_uart_rx_timeout1(uart_num) = ((reg_uart_rx_timeout1(uart_num) & (~UART_BW_MUL2)) | UART_BW_MUL2);//if over 2*(tmp_bwpc+1),one transaction end.
    //parity config
    if (Parity) {
        reg_uart_ctrl1(uart_num)  |= FLD_UART_CTRL1_PARITY_EN; //enable parity function
        if (PARITY_EVEN == Parity) {
            reg_uart_ctrl1(uart_num)  &= (~FLD_UART_CTRL1_PARITY_POLARITY); //enable even parity
        }
        else if (PARITY_ODD == Parity) {
            reg_uart_ctrl1(uart_num)  |= FLD_UART_CTRL1_PARITY_POLARITY; //enable odd parity
        }
    }
    else {
        reg_uart_ctrl1(uart_num)  &= (~FLD_UART_CTRL1_PARITY_EN); //disable parity function
    }

    //stop bit config
    reg_uart_ctrl1(uart_num) = ((reg_uart_ctrl1(uart_num) & (~FLD_UART_CTRL1_STOP_BIT)) | StopBit);

}
/**
 * @brief      Get the actual baud rate of UART.
 * @param[in]  uart_num - UART0/UART1.
 * @return     the actual baud rate(unit: bps); 0 means the uart clock divider is not enabled(uart_init()/uart_init_baudrate() has not been called).
 * @note
 *             -# baudrate = pclk/((div+1)*(bwpc+1)), the actual baud rate may not be exactly equal to the configured one;
 *             -# pclk is obtained from sys_clk.pclk, and div/bwpc are read from the current register values,
 *                so the interface can only be called after uart_init()/uart_init_baudrate();
 *             -# the return value is an integer division result, there may be a rounding error.
 */
unsigned int uart_get_baudrate(uart_num_e uart_num)
{
    unsigned int   pclk = (unsigned int)sys_clk.pclk * 1000 * 1000;               /* pclk is in MHz, convert to Hz */
    unsigned short div  = reg_uart_clk_div(uart_num) & FLD_UART_CLK_DIV;          /* clock divider, bit[14:0] */
    unsigned char  bwpc = reg_uart_ctrl0(uart_num) & FLD_UART_BPWC;              /* bit width per clock, bit[3:0] */

    /* return 0 if the uart clock divider is not enabled, i.e. uart_init()/uart_init_baudrate() has not been called;
       otherwise div/bwpc read as 0 and the result would be mistaken for a valid baud rate(pclk). */
    if (!(reg_uart_clk_div(uart_num) & FLD_UART_CLK_DIV_EN)) {
        return 0;
    }
    /* baudrate = pclk / ((div + 1) * (bwpc + 1)) */
    return pclk / ((div + 1) * (bwpc + 1));
}

/**
 * @brief      enable uart DMA mode, in dma mode, rx_dma_en and tx_dma_en must set 1 \n
 *             in no dma mode, rx_dma_en and tx_dma_en must set 0
 * @param[in]  uart_num - UART0, UART1.
 * @param[in]  rx_dma_en
 * @param[in]  tx_dma_en
 * @return     none
 * @note
 */
void uart_dma_enable(uart_num_e uart_num,unsigned char rx_dma_en, unsigned char tx_dma_en)
{
    if(rx_dma_en){
        /*This function enables auto clr function switch,if be enabled,when there is no data in fifo,
         the fifo will be automatically cleared and restored to the default state after rx_done.
         in dma mode, need to enable it.*/
        reg_uart_status1(uart_num) |= FLD_UART_AUTO_RXCLR_EN;
        /*This function enables rx_done function switch,
         in dma mode,need disable rx_done function.*/
        reg_uart_status1(uart_num)&=~FLD_UART_NDMA_RXDONE_EN;
        /*enable DMA function of rx */
        reg_uart_ctrl0(uart_num) |= FLD_UART_RX_DMA_EN ;
    }else{
        /*This function enables auto clr function switch,if be enabled,when there is no data in fifo,
         the fifo will be automatically cleared and restored to the default state after rx_done.
         * in no_dma, need to disable it, manual clearing is generally used*/
        reg_uart_status1(uart_num) &= ~FLD_UART_AUTO_RXCLR_EN;
        /*This function enables rx_done function switch,
         in no_dma mode,need enable rx_done function ,*/
        reg_uart_status1(uart_num) |= FLD_UART_NDMA_RXDONE_EN;
        /*disable DMA function of rx */
        reg_uart_ctrl0(uart_num) &= (~FLD_UART_RX_DMA_EN );
    }

    if(tx_dma_en){
        /*enable DMA function of tx */
        reg_uart_ctrl0(uart_num)  |= FLD_UART_TX_DMA_EN;

    }else{
        /*disable DMA function of tx */
        reg_uart_ctrl0(uart_num)    &= (~FLD_UART_TX_DMA_EN);
    }

}

/**
 * @brief     config the irq of uart tx and rx
 * @param[in] uart_num  - UART0, UART1.
 * @param[in] rx_irq_en - 1:enable rx irq. 0:disable rx irq
 * @param[in] tx_irq_en - 1:enable tx irq. 0:disable tx irq
 *                        (In general, nodma does not use this interrupt,is sent in polling mode, uart_tx_is_busy() is used to determine whether the sending is complete)
 * @return    none
 */
void uart_irq_enable(uart_num_e uart_num,unsigned char rx_irq_en, unsigned char tx_irq_en)
{
    if (rx_irq_en)
    {
        reg_uart_ctrl0(uart_num) |= FLD_UART_RX_IRQ_EN;
    }
    else
    {
        reg_uart_ctrl0(uart_num) &= (~FLD_UART_RX_IRQ_EN);
    }

    if (tx_irq_en)
    {
        reg_uart_ctrl0(uart_num) |= FLD_UART_TX_IRQ_EN;
    }
    else
    {
        reg_uart_ctrl0(uart_num) &= (~FLD_UART_TX_IRQ_EN);
    }
}

/**
 * @brief     configure the trigger level setting the rx_irq and tx_irq interrupt
 * @param[in] uart_num - UART0, UART1.
 * @param[in] rx_level - rx_irq trigger level value.When the number of rxfifo is greater than or equal to the rx_level, an interrupt is generated, and the interrupt flag is automatically cleared.
 * @param[in] tx_level - tx_irq trigger level value.When the number of txfifo is less than or equal to the tx_level, an interrupt is generated and the interrupt flag is automatically cleared.
 * @return    none
 */
void uart_ndma_irq_triglevel(uart_num_e uart_num,unsigned char rx_level, unsigned char tx_level)
{
    reg_uart_ctrl3(uart_num) = rx_level | (tx_level<<4);
}

/**
 * @brief     get the status of uart irq.
 * @param[in]  uart_num    - UART0, UART1.
 * @return    0: not uart irq ;
 *            not 0: indicate tx or rx irq
 */
unsigned char uart_ndma_irq_get(uart_num_e uart_num)
{
    return  (reg_uart_status0(uart_num)&FLD_UART_IRQ_FLAG );
}

/**
 * @brief     uart send data function with not DMA method.
 *            variable uart_TxIndex,it must cycle the four registers 0x90 0x91 0x92 0x93 for the design of SOC.
 *            so we need variable to remember the index.
 * @param[in] uart_num    - UART0, UART1.
 * @param[in] uartData - the data to be send.
 * @return    none
 */
void uart_ndma_send_byte(uart_num_e uart_num,unsigned char uartData)
{
    while((reg_uart_buf_cnt(uart_num)>>4)>7);

    reg_uart_data_buf(uart_num,uart_TxIndex[uart_num]) = uartData;

    uart_TxIndex[uart_num]++;
    uart_TxIndex[uart_num] &= 0x03;// cycle the four register 0x90 0x91 0x92 0x93.
}

/**
 * @brief     uart read data function with not DMA method.
 *            variable uart_RxIndex,it must cycle the four registers 0x90 0x91 0x92 0x93 for the design of SOC.
 *            so we need variable to remember the index.
 * @param[in] uart_num    - UART0, UART1.
 * @return    data received.
 */
unsigned char uart_ndma_read_byte(uart_num_e uart_num)
{
    unsigned char rx_data = reg_uart_data_buf(uart_num,uart_RxIndex[uart_num]);
    uart_RxIndex[uart_num]++;
    uart_RxIndex[uart_num] &= 0x03;// cycle the four register 0x90 0x91 0x92 0x93.
    return rx_data;
}

/**
 * @brief               This function is used to set the dma channel for uart tx.
 * 
 * @param uart_num[in]  - UART number.
 * @param chn           - dma channel number.
 */
void uart_set_tx_dma_config(uart_num_e uart_num, dma_chn_e chn)
{
    if (chn == DMA3)
    {
        reg_dma_mode(DMA3) = (reg_dma_mode(DMA3) & (~FLD_DMA_ADR_ACK));
    }
    else
    {
        reg_dma_mode(DMA3) = (reg_dma_mode(DMA3) & (~FLD_DMA_ADR_ACK)) | MASK_VAL(FLD_DMA_ADR_ACK, 2);
    }

    uart_dma_tx_chn[uart_num] = chn;
    if (uart_num == UART0)
    {
        dma_sel_req_func(uart_dma_tx_chn[uart_num], DMA_REQ_UART0_TX);
    }
    else if (uart_num == UART1)
    {
        dma_sel_req_func(uart_dma_tx_chn[uart_num], DMA_REQ_UART1_TX);
    }
}

/**
 * @brief               This function is used to set the dma channel for uart rx.
 * 
 * @param uart_num[in]  - UART number.
 * @param chn           - dma channel number.
 */
void uart_set_rx_dma_config(uart_num_e uart_num, dma_chn_e chn)
{
    if (chn == DMA2)
    {
        BM_CLR(reg_dma_mode(DMA2), BIT(5) | BIT(2));
    }
    else
    {
        BM_SET(reg_dma_mode(DMA2), BIT(5) | BIT(2));
    }

    uart_dma_rx_chn[uart_num] = chn;
    if (uart_num == UART0)
    {
        dma_sel_req_func(uart_dma_rx_chn[uart_num], DMA_REQ_UART0_RX);
    }
    else if (uart_num == UART1)
    {
        dma_sel_req_func(uart_dma_rx_chn[uart_num], DMA_REQ_UART1_RX);
    }
}

/**
 * @brief     Send an amount of data in DMA mode.
 * @param[in] uart_num    - UART0, UART1.
 * @param[in] Addr   - Pointer to data buffer. It must be 4-bytes aligned address,
 *                     The first four bytes of addr store the send length,the send length can only send (8175-4) bytes one time at most.
 * @return    none
 * @note      If you want to use uart DMA mode to send data, it is recommended to use this function.
 *            This function just triggers the sending action, you can use interrupt or polling with the FLD_UART_TX_DONE flag to judge whether the sending is complete.
 *            After the current packet has been sent, this FLD_UART_TX_DONE will be set to 1, and FLD_UART_TX_DONE interrupt can be generated.
 *              If you use interrupt mode, you need to call uart_clr_tx_done() in the interrupt processing function, uart_clr_tx_done() will set FLD_UART_TX_DONE to 0.
 *            Before invoking this interface, the uart_set_tx_dma_config interface must be called first.
 */
void uart_send_dma(uart_num_e uart_num, unsigned char *Addr)
{
    uart_clr_tx_done(uart_num);
    dma_set_buff_addr(uart_dma_tx_chn[uart_num], (unsigned int)Addr);
    dma_set_tx_buff_size(uart_dma_tx_chn[uart_num], 0x1ff);
    dma_chn_en(uart_dma_tx_chn[uart_num]);
    reg_dma_tx_rdy0 |= BIT(uart_dma_tx_chn[uart_num]);
}

/**
 * @brief     uart send data function, this  function tell the DMA to get data from the RAM and start
 *            the DMA transmission
 * @param[in] uart_num - UART0, UART1.
 * @param[in] byte - single byte data need to send
 * @return    1: send success ;
 *            0: DMA busy
 * @note
 */
 unsigned char uart_send_byte(uart_num_e uart_num, unsigned char byte)
{
    unsigned int addr;

    static unsigned char b[5] = {1, 0, 0, 0, 0};

    addr = (unsigned int)b;

    b[4] = byte;
    if (reg_uart_status1(uart_num) & FLD_UART_TX_DONE)
    {
        dma_set_buff_addr(uart_dma_tx_chn[uart_num], (unsigned int)addr);
        reg_dma_tx_rdy0 = BIT(uart_dma_tx_chn[uart_num]);
        return 1;
    }

    return 0;
}

/**
 * @brief     Receive an amount of data in DMA mode.
 * @param[in]  uart_num - UART0, UART1.
 * @param[in] RecvAddr - Pointer to data buffer, it must be 4-bytes aligned.
 * @param[in] RecvBufLen - Length of DMA in bytes, it must be multiple of 16,the maximum value can be up to 8175,
 *                         RecvBufLen contains the first four bytes to indicate the received length,so uart packet length needs to be no larger than (recBuffLen - 4).
 * @return    none
 * @note      -# If the dma receive length reaches the set length, the uart is still receiving data, no rxtimeout is generated,
 *               the dma will continue to receive, but no buff overflow occurs, and the loopback receive overwrites the received data.
 *            -# Before invoking this interface, the uart_set_rx_dma_config interface must be called first.
 */
void uart_recbuff_init(uart_num_e uart_num, unsigned char *RecvAddr, unsigned short RecvBufLen)
{
    dma_set_buff_addr(uart_dma_rx_chn[uart_num], (unsigned int)RecvAddr);
    dma_set_rx_buff_size(uart_dma_rx_chn[uart_num], RecvBufLen);
    dma_chn_en(uart_dma_rx_chn[uart_num]);
}

/**
 * @brief     This function determines whether parity error occurs once a packet arrives.
 * @param[in] uart_num - UART0, UART1.
 * @return    1: parity error ;
 *            0: no parity error
 */
unsigned char uart_is_parity_error(uart_num_e uart_num)
{
    return (reg_uart_status0(uart_num) & FLD_UART_RX_ERR_FLAG);
}

/**
 * @brief     This function clears parity error status once when it occurs.
 * @param[in] uart_num - UART0, UART1.
 * @return    none
 *
 * Note:
 *(1)DMA mode
 * RX FIFO will also be cleared when parity error flag is cleared .
 *(2)NON-DMA mode
 * When parity error occurs, clear parity error flag after UART receives the data.
 * Cycle the four registers (0x90 0x91 0x92 0x93) from register "0x90" to get data when UART receives the data next time.
 */
void uart_clear_parity_error(uart_num_e uart_num)
{
    reg_uart_status0(uart_num) = FLD_UART_CLEAR_RX_FLAG; //write 1 to clear
}

/**
 * @brief     UART hardware flow control configuration. Configure RTS pin.
 * @param[in] uart_num - UART0, UART1.
 * @param[in] Enable - enable or disable RTS function.
 * @param[in] Mode - set the mode of RTS(auto or manual).
 * @param[in] Thresh - threshold of trig RTS pin's level toggle(only for auto mode),
 *                     it means the number of bytes that has arrived in Rx buf.
 * @param[in] Invert - whether invert the output of RTS pin(only for auto mode)
 * @param[in] pin   - RTS pin select.
 * @return    none
 */

void uart_set_rts(uart_num_e uart_num,unsigned char Enable, UART_RTSModeTypeDef Mode, unsigned char Thresh, unsigned char Invert,  gpio_func_pin_e pin)
{
    if (Enable)
    {
        if(uart_num == UART0){
            gpio_set_mux_function((gpio_func_pin_e)pin, UART_RTS);//enable rts pin
        }
        else if(uart_num == UART1){
            gpio_set_mux_function((gpio_func_pin_e)pin, UART1_RTS);//enable rts pin
        }
        reg_uart_ctrl2(uart_num) |= FLD_UART_CTRL2_RTS_EN; //enable RTS function
    }
    else
    {
        reg_uart_ctrl2(uart_num) &= (~FLD_UART_CTRL2_RTS_EN); //disable RTS function
    }

    if (Mode)
    {
        reg_uart_ctrl2(uart_num) |= FLD_UART_CTRL2_RTS_MANUAL_EN;
    }
    else {
        reg_uart_ctrl2(uart_num) &= (~FLD_UART_CTRL2_RTS_MANUAL_EN);
    }

    if (Invert) {
        reg_uart_ctrl2(uart_num) |= FLD_UART_CTRL2_RTS_PARITY;
    }
    else {
        reg_uart_ctrl2(uart_num) &= (~FLD_UART_CTRL2_RTS_PARITY);
    }

    //set threshold
    reg_uart_ctrl2(uart_num) = ((reg_uart_ctrl2(uart_num) & (~FLD_UART_CTRL2_RTS_TRIG_LVL)) | (Thresh & FLD_UART_CTRL2_RTS_TRIG_LVL));
    }

/**
 * @brief     This function sets the RTS pin's level manually
 * @param[in] uart_num - UART0, UART1.
 * @param[in] Polarity - set the output of RTS pin(only for manual mode)
 * @return    none
 */

void uart_set_rts_level(uart_num_e uart_num,unsigned char Polarity)
{
    if (Polarity) {
        reg_uart_ctrl2(uart_num) |= FLD_UART_CTRL2_RTS_MANUAL_VAL;
    }
    else {
        reg_uart_ctrl2(uart_num) &= (~FLD_UART_CTRL2_RTS_MANUAL_VAL);
    }
}

/**
 * @brief      UART hardware flow control configuration. Configure CTS pin.4
 * @param[in]  uart_num - UART0, UART1.
 * @param[in]  Enable - enable or disable CTS function.
 * @param[in]  Select - when CTS's input equals to select, tx will be stopped
 * @param[in]  pin   - CTS pin select.
 * @return     none
 */
void uart_set_cts(uart_num_e uart_num,unsigned char Enable, unsigned char Select,gpio_func_pin_e pin)
{
    if (Enable)
    {
         //When the pad is configured with mux input and a pull-up resistor is required, gpio_input_en needs to be placed before gpio_function_dis,
        //otherwise first set gpio_input_disable and then call the mux function interface,the mux pad will may misread the short low-level timing.confirmed by minghai.20210709.
        gpio_input_en((gpio_pin_e)pin);//enable input
        if(uart_num == UART0){
            gpio_set_mux_function((gpio_func_pin_e)pin,UART_CTS_I);//enable cts pin
        }
        else if(uart_num == UART1){
            gpio_set_mux_function((gpio_func_pin_e)pin,UART1_CTS_I);//enable cts pin
        }
        reg_uart_ctrl1(uart_num)|= FLD_UART_CTRL1_CTS_EN; //enable CTS function
    }
    else
    {
        reg_uart_ctrl1(uart_num)  &= (~FLD_UART_CTRL1_CTS_EN); //disable CTS function
    }

    //Select Trigger Voltage
    if (Select)
    {
        reg_uart_ctrl1(uart_num)  |= FLD_UART_CTRL1_CTS_SELECT;
    }
    else
    {
        reg_uart_ctrl1(uart_num)  &= (~FLD_UART_CTRL1_CTS_SELECT);
    }
}

void uart_cts_disable(uart_num_e uart_num)
{
     reg_uart_ctrl1(uart_num)  &= (~FLD_UART_CTRL1_CTS_EN); //disable CTS function
}

/**
 * @brief      This function selects  pin for spi master or slave mode.
 * @param[in]  pin  - the selected pin.
 * @return     none
 */
void uart_set_pin_mux(gpio_func_pin_e pin,gpio_func_e function)
{
    if (pin != 0)
    {
         //When the pad is configured with mux input and a pull-up resistor is required, gpio_input_en needs to be placed before gpio_function_dis,
         //otherwise first set gpio_input_disable and then call the mux function interface,the mux pad will may misread the short low-level timing.confirmed by minghai.20210709.
        gpio_input_en((gpio_pin_e)pin);
        //note: pullup setting must before uart gpio config, cause it will lead to ERR data to uart RX buffer(confirmed by sihui&sunpeng)
        //GPIO_PIN_PULLUP_1M   GPIO_PIN_PULLUP_20K
         gpio_set_up_down_res((gpio_pin_e)pin, GPIO_PIN_PULLUP_20K);  //must, for stability and prevent from current leakage
        gpio_set_mux_function((gpio_func_pin_e)pin, function);
    }
}

/**
 * @brief      This function serves to select pin for UART module.
 * @param[in]  uart_num - UART0, UART1.
 * @param[in]  tx_pin   - the pin to send data.
 * @param[in]  rx_pin   - the pin to receive data.
 * @return     none
 */
void uart_gpio_set(uart_num_e uart_num, gpio_func_pin_e tx_pin, gpio_func_pin_e rx_pin)
{
    if ((gpio_func_pin_e)tx_pin != GPIO_NONE_PIN)
    {
        if (uart_num == UART0)
        {
            uart_set_pin_mux(tx_pin, UART_RTX_IO);
        }
        else if (uart_num == UART1)
        {
            uart_set_pin_mux(tx_pin, UART1_RTX_IO);
        }
    }
    if ((gpio_func_pin_e)rx_pin != GPIO_NONE_PIN)
    {
        if (uart_num == UART0)
        {
            uart_set_pin_mux(rx_pin, UART_RX_I);
        }
        else if (uart_num == UART1)
        {
            uart_set_pin_mux(rx_pin, UART1_RX_I);
        }
    }
}

/**
 * @brief   This function enables the irq when UART module receives error data.
 * @param[in] uart_num - UART0, UART1.
 * @return    none
 */
void uart_mask_error_irq_enable(uart_num_e uart_num)
{
   reg_uart_rx_timeout1(uart_num)|= FLD_UART_MASK_ERR_IRQ;
}
/**
 * @brief     This function disables the irq when UART module receives error data.
 * @param[in] uart_num - UART0, UART1.
 * @return    none
 */
void uart_mask_error_irq_dis(uart_num_e uart_num)
{
   reg_uart_rx_timeout1(uart_num)&= ~FLD_UART_MASK_ERR_IRQ;
}

/**
* @brief      This function serves to set rtx pin for UART module.
* @param[in]  uart_num - UART0, UART1.
* @param[in]  rtx_pin  - the rtx pin need to set.
* @return     none
*/
void uart_set_rtx_pin(uart_num_e uart_num,gpio_func_pin_e rtx_pin)
{
     //When the pad is configured with mux input and a pull-up resistor is required, gpio_input_en needs to be placed before gpio_function_dis,
    //otherwise first set gpio_input_disable and then call the mux function interface,the mux pad will may misread the short low-level timing.confirmed by minghai.20210709.
     gpio_input_en((gpio_pin_e)rtx_pin);
      gpio_set_up_down_res((gpio_pin_e)rtx_pin, GPIO_PIN_PULLUP_20K);
     if (uart_num == UART0)
     {
         gpio_set_mux_function(rtx_pin, UART_RTX_IO);
     }
     else if (uart_num == UART1)
     {
         gpio_set_mux_function(rtx_pin, UART1_RTX_IO);
     }
}
/**
 * @brief     This function enables the rx_done irq.
 * @param[in] uart_num - UART0, UART1.
 * @return    none
 */
void uart_rxdone_irq_en(uart_num_e uart_num)
{
    reg_uart_rx_timeout1(uart_num)|= FLD_UART_MASK_RXDONE_IRQ;
}
/**
 * @brief     This function disable the rx_done irq.
 * @param[in] uart_num - UART0, UART1.
 * @return    none
 */
void uart_rxdone_irq_dis(uart_num_e uart_num)
{
    reg_uart_rx_timeout1(uart_num)&= ~FLD_UART_MASK_RXDONE_IRQ;
}

