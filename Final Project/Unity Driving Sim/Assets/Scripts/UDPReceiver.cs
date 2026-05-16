using UnityEngine;
using System;
using System.Text;
using System.Net;
using System.Net.Sockets;
using System.Threading;

public class UDPReceiver : MonoBehaviour
{
    private Thread receiveThread;
    private UdpClient client; 
    public int port = 5005;

    // Statics so your Car Controller script can instantly read these values from anywhere!
    public static float steerInput = 0f;
    public static float gasInput = 0f;

    private bool isRunning = true;

    // This class structure must match the JSON payload sent from Python
    [Serializable]
    public class DrivingData
    {
        public float steer;
        public float gas;
    }

    void Start()
    {
        InitUDP();
    }

    private void InitUDP()
    {
        receiveThread = new Thread(new ThreadStart(ReceiveData));
        receiveThread.IsBackground = true;
        receiveThread.Start();
        Debug.Log("System: UDP Receiver thread started. Listening on port " + port);
    }

    private int debugLogCounter = 0;

    private void ReceiveData()
    {
        client = new UdpClient(port);
        client.Client.ReceiveTimeout = 1000; // Allows the thread to check `isRunning` safely
        
        while (isRunning)
        {
            try
            {
                // Wait for a broadcast packet from the Python script
                IPEndPoint anyIP = new IPEndPoint(IPAddress.Any, 0);
                byte[] data = client.Receive(ref anyIP);
                string jsonText = Encoding.UTF8.GetString(data);

                // Convert JSON string to driving float variables
                DrivingData parsedData = JsonUtility.FromJson<DrivingData>(jsonText);
                
                // Update the static inputs used by the game
                steerInput = parsedData.steer;
                gasInput = parsedData.gas;

                // DIAGNOSTIC CHECK: Print exactly once every ~30 packets so we know the firewall isn't blocking it
                debugLogCounter++;
                if (debugLogCounter >= 30)
                {
                    Debug.Log("UDP Link Active! Steer: " + steerInput + " | Gas: " + gasInput);
                    debugLogCounter = 0;
                }
            }
            catch (SocketException e)
            {
                // A timeout exception is expected constantly if Python isn't running. 
                // We ignore it so the thread doesn't crash.
                if (e.SocketErrorCode != SocketError.TimedOut)
                    Debug.Log("Socket exception: " + e.Message);
            }
            catch (Exception e)
            {
                Debug.LogWarning("UDP Error: " + e.Message);
            }
        }
    }

    void OnApplicationQuit()
    {
        // Gracefully kill the thread when you press stop in Unity
        isRunning = false;
        if (client != null)
        {
            client.Close();
        }
    }
}
