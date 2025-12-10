Imports System.Net.Http

Public Class Form1

    Dim client As New HttpClient()
    Dim espIP As String = "http://192.168.1.50" '<---------Change this to our ESP32 IP

    Private Async Sub btnStart_Click(sender As Object, e As EventArgs) Handles btnStart.Click
        Try
            Dim response = Await client.GetAsync(espIP & "/start")
            MessageBox.Show("Start command sent!")
        Catch ex As Exception
            MessageBox.Show("Error: " & ex.Message)
        End Try
    End Sub

    Private Async Sub btnStop_Click(sender As Object, e As EventArgs) Handles btnStop.Click
        Try
            Dim response = Await client.GetAsync(espIP & "/stop")
            MessageBox.Show("Stop command sent!")
        Catch ex As Exception
            MessageBox.Show("Error: " & ex.Message)
        End Try
    End Sub

    Private Async Sub btnEmergency_Click(sender As Object, e As EventArgs) Handles btnEmergency.Click
        Try
            Dim response = Await client.GetAsync(espIP & "/emergency")
            MessageBox.Show("EMERGENCY STOP sent!")
        Catch ex As Exception
            MessageBox.Show("Error: " & ex.Message)
        End Try
    End Sub

End Class
