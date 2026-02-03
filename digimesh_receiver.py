from digi.xbee.devices import XBeeDevice, RemoteXBeeDevice
from digi.xbee.models.address import XBee64BitAddress

usbserial = input("Path to your serial port? (Usually /dev/ttyUSB1) ")
baud_rate = int(input("Baud rate? "))

receiver = XBeeDevice(usbserial, baud_rate)

#Grabs path loss formula calibration values from file.
#RUN THE CALIBRATION BEFORE RANGE TESTING
try:
    with open('calibration_vals.txt','r') as cv:
        both_vars = cv.read()
    both_vars = both_vars.split(',')
    REF_RSSI = float(both_vars[0])
    N_PL = float(both_vars[1])
except FileNotFoundError:
    print('Error: The file "calibration_vals.txt" was not found. Please run the calibration before range testing.')
except Exception as e:
    print(e)
########

def est_distance(rssi, ref_rssi = REF_RSSI, n = N_PL):
    # using RSSI formula: d = 10**((ref_rssi - rssi) / (10*n))
    return 10 ** ((ref_rssi - rssi) / (10*n))
def received_callback(xbee_message):
    # Print the incoming payload, its rssi info, and estimated distance
    payload = xbee_message.data.decode('utf-8', errors='ignore')
    rssi_bytes = receiver.get_parameter('DB')
    incoming_rssi = xbee_message.rssi
    dist_estimation = est_distance(incoming_rssi)
    print(f"From {xbee_message.remote_device.get_64bit_addr()} | RSSI {incoming_rssi} dBm | d_est {dist_estimation:.1f} m | {payload}")

    # Create a RemoteXBeeDevice for the sender
    sender_device = RemoteXBeeDevice(receiver, xbee_message.remote_device.get_64bit_addr())

    # Send back acknowledgement, rssi, and distance data
    try:
        receiver.send_data(sender_device, f"Receive Successful | RSSI {incoming_rssi} | Est_Dist {dist_estimation:.1f}")
        print("Reply sent to %s" % sender_device.get_64bit_addr())
    except Exception as e:
        print("Failed to send reply:", e)

try:
    receiver.open()
    receiver.add_data_received_callback(received_callback)

    print("Listening for data... (Ctrl+C to stop)")
    while True:
        pass  # keeps program alive

except KeyboardInterrupt:
    print("\nStopped by user.")
finally:
    if receiver is not None and receiver.is_open():
        receiver.close()
