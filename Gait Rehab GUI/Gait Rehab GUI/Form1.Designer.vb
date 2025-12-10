<Global.Microsoft.VisualBasic.CompilerServices.DesignerGenerated()>
Partial Class Form1
    Inherits System.Windows.Forms.Form

    'Form overrides dispose to clean up the component list.
    <System.Diagnostics.DebuggerNonUserCode()>
    Protected Overrides Sub Dispose(disposing As Boolean)
        Try
            If disposing AndAlso components IsNot Nothing Then
                components.Dispose()
            End If
        Finally
            MyBase.Dispose(disposing)
        End Try
    End Sub

    'Required by the Windows Form Designer
    Private components As System.ComponentModel.IContainer

    'NOTE: The following procedure is required by the Windows Form Designer
    'It can be modified using the Windows Form Designer.
    'Do not modify it using the code editor.
    <System.Diagnostics.DebuggerStepThrough()>
    Private Sub InitializeComponent()
        Dim resources As System.ComponentModel.ComponentResourceManager = New System.ComponentModel.ComponentResourceManager(GetType(Form1))
        btnStart = New Button()
        btnStop = New Button()
        btnEmergency = New Button()
        DataGridView1 = New DataGridView()
        CType(DataGridView1, ComponentModel.ISupportInitialize).BeginInit()
        SuspendLayout()
        ' 
        ' btnStart
        ' 
        btnStart.AllowDrop = True
        btnStart.FlatStyle = FlatStyle.Popup
        btnStart.Font = New Font("Verdana", 12F, FontStyle.Bold, GraphicsUnit.Point, CByte(0))
        btnStart.Image = My.Resources.Resources.cc16b02de47e98ce56d31bbdfe819d7d
        btnStart.Location = New Point(89, 154)
        btnStart.Name = "btnStart"
        btnStart.Size = New Size(167, 66)
        btnStart.TabIndex = 0
        btnStart.Text = "START"
        btnStart.UseVisualStyleBackColor = True
        ' 
        ' btnStop
        ' 
        btnStop.BackColor = Color.Red
        btnStop.FlatStyle = FlatStyle.Popup
        btnStop.Font = New Font("Verdana", 12F, FontStyle.Bold, GraphicsUnit.Point, CByte(0))
        btnStop.Location = New Point(89, 276)
        btnStop.Name = "btnStop"
        btnStop.Size = New Size(167, 66)
        btnStop.TabIndex = 1
        btnStop.Text = "STOP"
        btnStop.UseVisualStyleBackColor = False
        ' 
        ' btnEmergency
        ' 
        btnEmergency.BackColor = Color.FromArgb(CByte(255), CByte(128), CByte(0))
        btnEmergency.FlatStyle = FlatStyle.Popup
        btnEmergency.Font = New Font("Verdana", 12F, FontStyle.Bold, GraphicsUnit.Point, CByte(0))
        btnEmergency.Location = New Point(89, 400)
        btnEmergency.Name = "btnEmergency"
        btnEmergency.Size = New Size(167, 66)
        btnEmergency.TabIndex = 2
        btnEmergency.Text = "EMERGENCY"
        btnEmergency.UseVisualStyleBackColor = False
        ' 
        ' DataGridView1
        ' 
        DataGridView1.ColumnHeadersHeightSizeMode = DataGridViewColumnHeadersHeightSizeMode.AutoSize
        DataGridView1.Location = New Point(342, 62)
        DataGridView1.Name = "DataGridView1"
        DataGridView1.RowHeadersWidth = 51
        DataGridView1.Size = New Size(605, 521)
        DataGridView1.TabIndex = 3
        ' 
        ' Form1
        ' 
        AutoScaleDimensions = New SizeF(8F, 20F)
        AutoScaleMode = AutoScaleMode.Font
        BackColor = SystemColors.ActiveCaption
        ClientSize = New Size(1048, 659)
        Controls.Add(DataGridView1)
        Controls.Add(btnEmergency)
        Controls.Add(btnStop)
        Controls.Add(btnStart)
        ForeColor = Color.Black
        Icon = CType(resources.GetObject("$this.Icon"), Icon)
        Name = "Form1"
        Text = "Gait Rehabilitation "
        CType(DataGridView1, ComponentModel.ISupportInitialize).EndInit()
        ResumeLayout(False)
    End Sub

    Friend WithEvents btnStart As Button
    Friend WithEvents btnStop As Button
    Friend WithEvents btnEmergency As Button
    Friend WithEvents DataGridView1 As DataGridView

End Class
